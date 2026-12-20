/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 14:34:41 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/20 16:12:40 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int wait_dongles(t_dongle *dongle, t_coder *coder)
{
	struct timespec time;

	if (dongle->occupied || &dongle->heap.items[0] != coder)
		retuen (pthread_cond_wait(&dongle->cond, &dongle->mutex));
	time.tv_sec = dongle->avaliable_at / 1000;
	time.tv_nsec = (dongle->avaliable_at % 1000) * 1000000;
	return (pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &time));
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