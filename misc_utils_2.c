/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   misc_utils_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 16:55:26 by dfarhat           #+#    #+#             */
/*   Updated: 2026/07/09 17:46:25 by dfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define _XOPEN_SOURCE 500
#include "codexion.h"
#include <unistd.h>

int	is_stopped(t_simulation *sim)
{
	int	val;

	pthread_mutex_lock(&sim->stop_mutex);
	val = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (val);
}

void	precise_sleep(long ms, t_simulation *sim)
{
	long long	end;

	end = get_timestamp_ms() + ms;
	while (get_timestamp_ms() < end && !is_stopped(sim))
		usleep(500);
}

void	set_state(t_coder *coder, t_coder_state state)
{
	pthread_mutex_lock(&coder->state_mutex);
	coder->state = state;
	pthread_mutex_unlock(&coder->state_mutex);
}

void	mark_coder_done(t_simulation *sim)
{
	pthread_mutex_lock(&sim->finished_mutex);
	sim->coders_done++;
	if (sim->coders_done >= sim->config.number_of_coders)
	{
		pthread_mutex_lock(&sim->stop_mutex);
		sim->stop = 1;
		pthread_mutex_unlock(&sim->stop_mutex);
	}
	pthread_mutex_unlock(&sim->finished_mutex);
}
