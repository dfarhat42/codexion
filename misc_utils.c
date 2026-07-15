/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   misc_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 15:17:03 by dfarhat           #+#    #+#             */
/*   Updated: 2026/07/14 11:49:58 by dfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <sys/time.h>
#include <stdio.h>

long long	get_timestamp_ms(void)
{
	long long		timestamp;
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	timestamp = 0;
	timestamp += (long long)(tv.tv_sec * 1000);
	timestamp += (long long)(tv.tv_usec / 1000);
	return (timestamp);
}

long	get_next_seq(t_simulation *sim)
{
	long	seq;

	pthread_mutex_lock(&sim->seq_mutex);
	seq = sim->seq_counter++;
	pthread_mutex_unlock(&sim->seq_mutex);
	return (seq);
}

void	set_timeout(struct timespec *ts, int ms_from_now)
{
	long long	now_and_timeout;

	now_and_timeout = get_timestamp_ms() + ms_from_now;
	ts->tv_sec = now_and_timeout / 1000;
	ts->tv_nsec = (now_and_timeout % 1000) * 1000000;
}

void	log_state(t_simulation *sim, int id, char *msg)
{
	long long	timestamp_from_start;

	timestamp_from_start = get_timestamp_ms() - sim->start_timestamp;
	pthread_mutex_lock(&sim->log);
	printf("%lld %i %s\n", timestamp_from_start, id, msg);
	pthread_mutex_unlock(&sim->log);
}
