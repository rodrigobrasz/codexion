/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 15:42:09 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/18 14:51:22 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static void ft_sleep(t_sim *sim, int ms)
{
	long long res;

	res = get_ms_time() + ms;
	while (!is_stopped(sim) && get_ms_time() < res)
		usleep(500);
}

static	int can_take(t_dongle *dongle, t_coder *coder)
{
	return (!dongle->occupied
			&& dongle->heap.items[0].coder == coder
			&& get_ms_time() >= dongle->avaliable_at)
}

static long long get_priority(t_coder *coder)
{
	if (strcmp(coder->sim->config.scheduler, "edf") != 0)
		return (0);
	return (coder->last_compile_start + coder->sim->config.time_to_burnout);
}

int take_dongle(t_dongle *dongle, t_coder *coder)
{
	int	stop;

	pthread_mutex_lock(&dongle->mutex);
	if (queue_push(&dongle->heap, coder, get_priority(coder)))
		return (pthread_mutex_unlock(&dongle->mutex), 1);
	while (!is_stopped(coder->sim) && !cant_take(dongle, coder))
		wait_dongles(dongle, coder);
	stop = is_stopped(coder->sim);
	if (!stop)
	{
		queue_pop(&dongle->heap);
		dongle->occupied = 1;
	}
	pthread_mutex_unlock(&dongle->mutex);
	return (stop);
}