/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 12:19:45 by dfarhat           #+#    #+#             */
/*   Updated: 2026/07/11 14:21:00 by dfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	start_threads(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		if (pthread_create(&sim->coders[i].thread_id,
				NULL, coder_routine, &sim->coders[i]) != 0)
			return (error());
		i++;
	}
	if (pthread_create(&sim->monitor, NULL, monitor_routine, sim) != 0)
		return (error());
	return (1);
}

void	join_threads(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		pthread_join(sim->coders[i].thread_id, NULL);
		i++;
	}
	pthread_join(sim->monitor, NULL);
}

int	main(int argc, char **argv)
{
	t_config		config;
	t_simulation	sim;

	if (!parse(argv, argc, &config))
		return (0);
	if (!init_simulation(&sim, &config))
		return (0);
	if (!start_threads(&sim))
	{
		destroy_simulation(&sim);
		return (0);
	}
	join_threads(&sim);
	destroy_simulation(&sim);
}
