/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfarhat <dfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 16:47:01 by dfarhat           #+#    #+#             */
/*   Updated: 2026/07/14 13:33:27 by dfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <pthread.h>

int	acquire_helper(t_dongle *dongle, t_simulation *sim, t_request *req)
{
	struct timespec	timeout;

	while (1)
	{
		if (is_stopped(sim))
		{
			pthread_mutex_unlock(&dongle->mutex);
			return (0);
		}
		if (!heap_is_empty(&dongle->requests)
			&& heap_peek(&dongle->requests).coder_id == req->coder_id
			&& dongle->available
			&& (get_timestamp_ms()
				- dongle->last_release_time >= sim->config.dongle_cooldown))
		{
			heap_pop(&dongle->requests);
			dongle->available = 0;
			pthread_mutex_unlock(&dongle->mutex);
			log_state(sim, req->coder_id, "has taken a dongle");
			return (1);
		}
		set_timeout(&timeout, 1);
		pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &timeout);
	}
}

int	acquire_dongle(t_coder *coder, t_dongle *dongle, t_simulation *sim)
{
	t_request		req;

	req.coder_id = coder->id;
	req.seq = get_next_seq(sim);
	if (sim->config.scheduler == EDF)
		req.key = coder->last_compile_start + sim->config.time_to_burnout;
	if (sim->config.scheduler == FIFO)
		req.key = req.seq;
	pthread_mutex_lock(&dongle->mutex);
	heap_push(&dongle->requests, req);
	return (acquire_helper(dongle, sim, &req));
}

void	release_dongle(t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->available = 1;
	dongle->last_release_time = get_timestamp_ms();
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}

int	acquire_both_dongles(t_coder *coder, t_simulation *sim)
{
	t_dongle	*first;
	t_dongle	*second;

	if (sim->config.number_of_coders == 1)
		return (acquire_dongle(coder, coder->left_dongle, sim), 0);
	if (coder->left_dongle->id < coder->right_dongle->id)
	{
		first = coder->left_dongle;
		second = coder->right_dongle;
	}
	else
	{
		first = coder->right_dongle;
		second = coder->left_dongle;
	}
	if (!acquire_dongle(coder, first, sim))
		return (0);
	if (!acquire_dongle(coder, second, sim))
	{
		release_dongle(first);
		return (0);
	}
	return (1);
}

void	release_both_dongles(t_coder *coder, t_simulation *sim)
{
	release_dongle(coder->left_dongle);
	if (sim->config.number_of_coders > 1)
		release_dongle(coder->right_dongle);
}
