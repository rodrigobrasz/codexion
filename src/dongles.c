/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 14:34:41 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/22 14:40:50 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static	int	can_take(t_dongle *dongle, t_coder *coder)
{
	return (!dongle->occupied
		&& dongle->heap.items[0].coder == coder
		&& get_ms_time() >= dongle->avaliable_at);
}

static int	wait_dongles(t_dongle *dongle, t_coder *coder)
{
	struct timespec	time;

	if (dongle->occupied || dongle->heap.items[0].coder != coder)
		return (pthread_cond_wait(&dongle->cond, &dongle->mutex));
	time.tv_sec = dongle->avaliable_at / 1000;
	time.tv_nsec = (dongle->avaliable_at % 1000) * 1000000;
	return (pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &time));
}

int	take_dongle(t_dongle *dongle, t_coder *coder)
{
	int	stop;

	pthread_mutex_lock(&dongle->mutex);
	if (queue_push(&dongle->heap, coder, get_priority(coder)))
		return (pthread_mutex_unlock(&dongle->mutex), 1);
	while (!is_stopped(coder->sim) && !can_take(dongle, coder))
		wait_dongles(dongle, coder);
	stop = is_stopped(coder->sim);
	if (!stop)
	{
		queue_remove(&dongle->heap, coder);
		dongle->occupied = 1;
	}
	pthread_mutex_unlock(&dongle->mutex);
	return (stop);
}

void	release_dongle(t_dongle *dongle, int cooldown)
{
	long long	ready_at;

	ready_at = get_ms_time() + cooldown;
	pthread_mutex_lock(&dongle->mutex);
	dongle->occupied = 0;
	dongle->avaliable_at = ready_at;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}

long long	get_priority(t_coder *coder)
{
	long long	last;

	if (strcmp(coder->sim->config.scheduler, "edf") != 0)
		return (0);
	pthread_mutex_lock(&coder->sim->mutex);
	last = coder->last_compile_start;
	pthread_mutex_unlock(&coder->sim->mutex);
	return (last + coder->sim->config.time_to_burnout);
}
