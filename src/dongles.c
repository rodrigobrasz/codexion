/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 14:34:41 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/18 14:49:07 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int wait_dongles(t_dongle *dongle, t_coder *coder)
{
	struct timespec time;

	if (dongle->occupied || &dongle->heap.items[0] != coder)
		pthread_cond_wait(&dongle->cond, &dongle->mutex);
	else
	{
		time.tv_sec = dongle->avaliable_at / 1000;
		time.tv_nsec = (dongle->avaliable_at % 1000) * 1000000;
		pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &time);
	}
}