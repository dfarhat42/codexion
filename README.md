*This project has been created as part of the 42 curriculum by dfarhat.*

# Codexion

## Description

Codexion is a concurrency simulation built around a classic resource-sharing
problem. A configurable number of coders sit around a circular co-working
hub, sharing USB dongles arranged between each pair of neighbors. To
compile, a coder must hold both their left and right dongle simultaneously;
otherwise they cycle between debugging and refactoring. Coders who fail to
start a new compile within a configurable time window burn out, ending the
simulation.

The goal of the project is to correctly implement multithreaded resource
arbitration using POSIX threads, mutexes, and condition variables — handling
fairness (FIFO or Earliest-Deadline-First scheduling), dongle cooldowns,
precise burnout detection, and deadlock-free acquisition of paired resources,
all without global variables or a standard-library priority queue.

## Instructions

### Compilation

```sh
make
```

Produces the `codexion` executable. Also supports `clean`, `fclean`, and
`re`.

### Usage

```sh
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
    time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders (and dongles) |
| `time_to_burnout` | ms before an idle coder burns out |
| `time_to_compile` | ms spent compiling |
| `time_to_debug` | ms spent debugging |
| `time_to_refactor` | ms spent refactoring |
| `number_of_compiles_required` | Compiles needed per coder before the simulation stops successfully |
| `dongle_cooldown` | ms a dongle must rest after release before it can be taken again |
| `scheduler` | `fifo` or `edf` — arbitration policy for dongle requests |

Example:

```sh
./codexion 5 800 200 200 200 5 50 fifo
```

All arguments are mandatory and strictly validated: negative numbers,
non-integer values, and any scheduler value other than exactly `fifo` or
`edf` are rejected before the simulation starts.

## Resources

- `man pthread_mutex_lock`, `man pthread_cond_timedwait`, `man gettimeofday`
  — POSIX reference documentation for the exact semantics of the threading
  primitives used.
- Classic "Dining Philosophers" problem — as the conceptual basis for the
  paired dongle acquisition and its deadlock-avoidance strategy.
- Valgrind (memcheck) and Helgrind documentation, for interpreting memory
  and race-detection reports produced while testing.

### AI usage

An AI assistant (Claude) was used throughout development as a design and
debugging partner, not as a code generator to copy-paste blindly. Concretely,
it was used for:

- **Architecture discussion**: talking through the overall struct layout
  (`t_simulation`, `t_coder`, `t_dongle`, `t_heap`), and clarifying *why*
  certain design choices were needed (e.g. per-dongle mutexes instead of one
  global mutex, per-coder state mutexes for monitor-thread visibility,
  resolving the circular struct dependency between `t_coder` and
  `t_simulation` via forward declarations).
- **Explaining synchronization primitives conceptually**: understanding what
  `pthread_cond_wait`/`pthread_cond_timedwait` actually do at the OS level
  (atomic unlock-and-sleep, automatic re-lock on wake), and why a condition
  variable is needed at all instead of busy-polling.
- **Reviewing and debugging hand-written code**: every function shown to the
  AI (heap push/pop/sift, dongle acquire/release, the coder thread loop, the
  monitor thread, `main`, the Makefile) was written independently first and
  then checked line-by-line, which caught several real bugs — including an
  off-by-one index in `heap_pop` (`heap->size - 1` vs `heap->size` after
  decrementing, causing an out-of-bounds read confirmed by Valgrind), a
  missing `stop`-flag check inside the dongle-acquisition wait loop that
  allowed threads to keep running after a burnout, and an initialization-order
  bug where `last_compile_start` was seeded from an uninitialized
  `start_timestamp`.
- **Interpreting tool output**: understanding a Valgrind invalid-read report
  and a Helgrind "dubious lock" warning well enough to trace each back to a
  specific line of code (or, in the Helgrind case, to conclude — after
  manually re-verifying the relevant lock/unlock ordering — that it was a
  known tool artifact associated with `pthread_cond_timedwait`, rather than
  an actual data race).
- **Test-plan design**: deriving a structured list of test cases directly
  from the subject's requirements (argument validation, the single-coder
  edge case, burnout precision, fairness/starvation, deadlock stress
  testing, cooldown timing, and log serialization).

All AI-suggested code and explanations were rewritten, tested, and verified
independently (including under Valgrind and Helgrind) before being
considered part of the project, in line with the project's AI usage
guidelines.

## Blocking cases handled

- **Deadlock prevention (Coffman conditions)**: a coder needs two dongles
  simultaneously (mutual exclusion + hold-and-wait are inherent to the
  problem). To break the possibility of circular wait, every coder acquires
  its two dongles in a fixed global order — the lower-`id` dongle is always
  requested first, regardless of which side (left/right) it is for that
  coder. This makes a circular chain of "holding one, waiting on the next"
  impossible, since all coders agree on the same acquisition order.
  `number_of_coders == 1` is treated as an explicit special case (a single
  dongle, acquired once) to avoid a self-deadlock from a thread trying to
  lock a mutex it already holds.
- **Starvation prevention / liveness**: each dongle owns a hand-rolled
  binary-heap priority queue of pending requests. Under `fifo`, requests are
  ordered by a global monotonically increasing sequence number, guaranteeing
  first-come-first-served access. Under `edf`, requests are ordered by each
  coder's burnout deadline (`last_compile_start + time_to_burnout`), with the
  sequence number as a deterministic tie-breaker for equal deadlines. Either
  way, a coder is only allowed to take a free dongle once it is at the top of
  that dongle's queue, so no waiting coder can be perpetually skipped.
- **Cooldown handling**: every dongle records `last_release_time`. A
  coder at the head of the queue may only actually take the dongle once
  `now - last_release_time >= dongle_cooldown`; otherwise it keeps waiting
  (re-checked via `pthread_cond_timedwait`'s periodic wake-ups) until the
  cooldown has fully elapsed.
- **Precise burnout detection**: a dedicated monitor thread polls every
  coder's `last_compile_start` at a fine interval (1 ms) against
  `time_to_burnout`, so a burnout is logged well within the required 10 ms
  window of the actual deadline. Once detected, a global `stop` flag is set;
  every coder thread checks this flag both between phases and inside the
  dongle-acquisition wait loop, so no thread continues logging normal state
  transitions after a burnout has occurred.
- **Log serialization**: all log output goes through a single function
  guarded by one dedicated logging mutex, so two threads can never produce
  interleaved or torn output on the same line.

## Thread synchronization mechanisms

- **`pthread_mutex_t` (per dongle)**: protects that dongle's own mutable
  state (`available`, `last_release_time`, its request heap). Using one
  mutex per dongle rather than a single global mutex allows unrelated
  dongles to be accessed concurrently by different coders, instead of
  serializing all dongle activity through one lock.
- **`pthread_cond_t` (per dongle)**: lets a coder thread that cannot yet
  take a dongle sleep instead of busy-waiting. `pthread_cond_timedwait` is
  used specifically (rather than a plain `pthread_cond_wait`) because
  cooldown expiry is a passage of time rather than an event any thread
  explicitly signals — the short timeout (1 ms) lets a waiting thread
  periodically re-check "is cooldown over yet, and is it my turn?" even if
  nobody calls `broadcast` again. `release_dongle` calls
  `pthread_cond_broadcast` (not `signal`) because multiple coders can be
  waiting on the same dongle at once, and every waiter must wake up to
  re-evaluate the priority queue — only the one actually at the head
  proceeds, the rest re-enter the wait.
- **Per-coder `state_mutex`**: each coder's `state`, `last_compile_start`,
  and `compiles_done` fields are written by that coder's own thread but read
  concurrently by the monitor thread. All such reads and writes are wrapped
  in that coder's own `state_mutex`. This is not needed to prevent
  coder-vs-coder contention (each coder only ever writes its own fields) —
  it exists specifically for coder-vs-monitor visibility and to avoid
  undefined-behavior data races between a writer and a concurrent reader.
- **Global `stop_mutex`**: guards the shared `stop` flag, written by the
  monitor thread and read by every coder thread every iteration. Even though
  a plain boolean write/read might "work" on typical hardware, doing so
  without a lock is a data race in C and gives no visibility guarantee
  across threads — the mutex ensures every thread observes the flag change
  promptly and correctly.
- **Global `log_mutex`**: serializes every call to the logging function so
  concurrent log lines from different threads never interleave.
- **Global `seq_mutex`**: protects a single monotonically increasing counter
  used to timestamp the arrival order of every dongle request, which drives
  FIFO ordering and breaks EDF ties deterministically.
- **Race-condition prevention in practice**: every field that is written by
  one thread and read by another is only ever accessed while holding its
  associated mutex — dongle state under the dongle's mutex, coder state
  under that coder's `state_mutex`, the stop flag under `stop_mutex`, the
  sequence counter under `seq_mutex`, and all `printf` output under
  `log_mutex`. The implementation was tested under Valgrind (memcheck, to
  confirm no invalid memory access or leaks) and Helgrind (to check for
  unlocked accesses to shared state); a single Helgrind "dubious lock"
  warning tied to `pthread_cond_timedwait` was investigated by manually
  re-verifying that the associated `release_dongle` function correctly holds
  its mutex across the entire lock → modify → broadcast → unlock sequence,
  and was assessed as a known tool artifact rather than an actual race.
