/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 17:14:30 by dfarhat           #+#    #+#             */
/*   Updated: 2026/07/14 12:03:19 by dfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define _XOPEN_SOURCE 500
#include "codexion.h"
#include <unistd.h>
#include <stdio.h>

void	refactor_and_debug(t_simulation *sim, t_coder *coder)
{
	if (is_stopped(sim))
		return ;
	set_state(coder, DEBUGGING);
	log_state(sim, coder->id, "is debugging");
	precise_sleep(sim->config.time_to_debug, sim);
	if (is_stopped(sim))
		return ;
	set_state(coder, REFACTORING);
	log_state(sim, coder->id, "is refactoring");
	precise_sleep(sim->config.time_to_refactor, sim);
}

void	*coder_routine(void *arg)
{
	t_coder			*coder;
	t_simulation	*sim;

	coder = (t_coder *)arg;
	sim = coder->sim;
	while (!is_stopped(sim))
	{
		if (!acquire_both_dongles(coder, sim))
			break ;
		pthread_mutex_lock(&coder->state_mutex);
		coder->last_compile_start = get_timestamp_ms();
		coder->state = COMPILING;
		pthread_mutex_unlock(&coder->state_mutex);
		log_state(sim, coder->id, "is compiling");
		precise_sleep(sim->config.time_to_compile, sim);
		release_both_dongles(coder, sim);
		coder->compiles_done++;
		if (coder->compiles_done >= sim->config.number_of_compiles_required)
			mark_coder_done(sim);
		refactor_and_debug(sim, coder);
	}
	return (NULL);
}

int	poll_coders(t_simulation *sim)
{
	int			i;
	long long	now;
	long long	last_start;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].state_mutex);
		last_start = sim->coders[i].last_compile_start;
		pthread_mutex_unlock(&sim->coders[i].state_mutex);
		now = get_timestamp_ms();
		if (now - last_start > sim->config.time_to_burnout)
		{
			pthread_mutex_lock(&sim->stop_mutex);
			sim->stop = 1;
			pthread_mutex_unlock(&sim->stop_mutex);
			log_state(sim, sim->coders[i].id, "burned out");
			return (1);
		}
		i++;
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_simulation	*sim;

	sim = (t_simulation *)arg;
	while (!is_stopped(sim))
	{
		if (poll_coders(sim))
			return (NULL);
		usleep(1000);
	}
	return (NULL);
}
