/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 13:33:34 by dfarhat           #+#    #+#             */
/*   Updated: 2026/07/14 12:01:47 by dfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <pthread.h>

typedef struct s_request
{
	int		coder_id;
	long	key;
	long	seq;
}	t_request;

typedef struct s_heap
{
	t_request	*data;
	int			capacity;
	int			size;
	int			(*cmp)(t_request *a, t_request *b);
}	t_heap;

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef enum e_coder_state
{
	COMPILING,
	DEBUGGING,
	REFACTORING,
	TAKING_DONGLE,
	BURNT_OUT
}	t_coder_state;

typedef struct s_config
{
	int			number_of_coders;
	int			time_to_burnout;
	int			time_to_compile;
	int			time_to_debug;
	int			time_to_refactor;
	int			number_of_compiles_required;
	int			dongle_cooldown;
	t_scheduler	scheduler;
}	t_config;

typedef struct s_dongle
{
	int				id;
	int				available;
	long long		last_release_time;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_heap			requests;
}	t_dongle;

typedef struct s_simulation	t_simulation;

typedef struct s_coder
{
	int				id;
	t_simulation	*sim;
	int				compiles_done;
	long long		last_compile_start;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	t_coder_state	state;
	pthread_mutex_t	state_mutex;
	pthread_t		thread_id;
}	t_coder;

typedef struct s_simulation
{
	t_coder			*coders;
	t_dongle		*dongles;
	t_config		config;
	long long		start_timestamp;
	int				stop;
	pthread_mutex_t	stop_mutex;
	long			seq_counter;
	pthread_mutex_t	seq_mutex;
	pthread_mutex_t	log;
	int				coders_done;
	pthread_mutex_t	finished_mutex;
	pthread_t		monitor;
}	t_simulation;

int			ft_isdigit(int c);
int			ft_strlen(const char *s);
int			is_entirely_int(char *ptr);
int			cmp_edf(t_request *a, t_request *b);
int			cmp_fifo(t_request *a, t_request *b);
void		swap(t_request *a, t_request *b);
void		heapify_down(t_heap *heap, int i);
void		heap_init(t_heap *heap, int capacity, t_scheduler scheduler_type);
void		heap_push(t_heap *heap, t_request req);
t_request	heap_pop(t_heap *heap);
t_request	heap_peek(t_heap *heap);
int			heap_is_empty(t_heap *heap);
void		heap_destroy(t_heap *heap);
int			error(void);
long long	get_timestamp_ms(void);
int			init_simulation(t_simulation *sim, t_config *config);
void		destroy_simulation(t_simulation *sim);
long		get_next_seq(t_simulation *sim);
void		set_timeout(struct timespec *ts, int ms_from_now);
void		log_state(t_simulation *sim, int id, char *msg);
int			is_stopped(t_simulation *sim);
void		precise_sleep(long ms, t_simulation *sim);
void		mark_coder_done(t_simulation *sim);
void		set_state(t_coder *coder, t_coder_state state);
void		*coder_routine(void *arg);
void		*monitor_routine(void *arg);
int			parse(char **argv, int argc, t_config *config);
int			acquire_both_dongles(t_coder *coder, t_simulation *sim);
void		release_both_dongles(t_coder *coder, t_simulation *sim);
#endif
