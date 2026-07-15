/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 13:44:30 by dfarhat           #+#    #+#             */
/*   Updated: 2026/07/15 12:14:26 by dfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>
#include <pthread.h>
#include <stdio.h>

void	init_coders(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].left_dongle = &sim->dongles[i];
		sim->coders[i].right_dongle = &sim->dongles[(i + 1)
			% sim->config.number_of_coders];
		sim->coders[i].compiles_done = 0;
		sim->coders[i].last_compile_start = sim->start_timestamp;
		sim->coders[i].state = REFACTORING;
		pthread_mutex_init(&sim->coders[i].state_mutex, NULL);
		sim->coders[i].sim = sim;
		i++;
	}
}

void	init_dongles(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		heap_init(&sim->dongles[i].requests,
			sim->config.number_of_coders, sim->config.scheduler);
		pthread_mutex_init(&sim->dongles[i].mutex, NULL);
		pthread_cond_init(&sim->dongles[i].cond, NULL);
		sim->dongles[i].available = 1;
		sim->dongles[i].last_release_time = 0;
		sim->dongles[i].id = i;
		i++;
	}
}

int	init_simulation(t_simulation *sim, t_config *config)
{
	sim->config = *config;
	sim->dongles = ((t_dongle *)malloc(sizeof(t_dongle)
				* config->number_of_coders));
	if (!sim->dongles)
		return (error());
	sim->coders = ((t_coder *)malloc(sizeof(t_coder)
				* config->number_of_coders));
	if (!sim->coders)
	{
		free(sim->dongles);
		return (error());
	}
	pthread_mutex_init(&sim->log, NULL);
	pthread_mutex_init(&sim->stop_mutex, NULL);
	sim->stop = 0;
	sim->start_timestamp = get_timestamp_ms();
	sim->seq_counter = 0;
	pthread_mutex_init(&sim->seq_mutex, NULL);
	pthread_mutex_init(&sim->finished_mutex, NULL);
	sim->coders_done = 0;
	init_dongles(sim);
	init_coders(sim);
	return (1);
}

void	destroy_simulation(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		heap_destroy(&sim->dongles[i].requests);
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		pthread_mutex_destroy(&sim->coders[i].state_mutex);
		pthread_cond_destroy(&sim->dongles[i].cond);
		i++;
	}
	free(sim->coders);
	free(sim->dongles);
	sim->coders = NULL;
	sim->dongles = NULL;
	pthread_mutex_destroy(&sim->log);
	pthread_mutex_destroy(&sim->stop_mutex);
	pthread_mutex_destroy(&sim->seq_mutex);
}
