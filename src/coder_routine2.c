/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:52:10 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/22 16:14:38 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	wait_for_pair(t_sim *sim, t_coder *coder)
{
	long long		ready_at;
	struct timespec	deadline;

	ready_at = pair_ready_at(coder);
	if (pair_is_turn(sim, coder) && pair_is_free(coder))
	{
		deadline.tv_sec = ready_at / 1000;
		deadline.tv_nsec = (ready_at % 1000) * 1000000;
		pthread_cond_timedwait(&sim->cond, &sim->mutex, &deadline);
	}
	else
		pthread_cond_wait(&sim->cond, &sim->mutex);
}

void	grant_pair(t_sim *sim, t_coder *coder)
{
	long long	now;

	now = get_ms_time();
	queue_remove(&sim->pending, coder);
	pthread_cond_broadcast(&sim->cond);
	coder->left_dongle->occupied = 1;
	coder->right_dongle->occupied = 1;
	coder->last_compile_start = now;
	printf("%lld %d has taken a dongle\n", now - sim->started_at, coder->id);
	printf("%lld %d has taken a dongle\n", now - sim->started_at, coder->id);
	printf("%lld %d is compiling\n", now - sim->started_at, coder->id);
}

int	take_pair(t_coder *coder)
{
	t_sim	*sim;
	long	priority;
	int		stopped;

	sim = coder->sim;
	priority = get_priority(coder);
	pthread_mutex_lock(&sim->mutex);
	if (queue_push(&sim->pending, coder, priority))
		return (pthread_mutex_unlock(&sim->mutex), 1);
	while (!sim->stopped && !pair_can_start(sim, coder))
		wait_for_pair(sim, coder);
	stopped = sim->stopped;
	if (!stopped)
		grant_pair(sim, coder);
	pthread_mutex_unlock(&sim->mutex);
	return (stopped);
}

void	release_pair(t_coder *coder)
{
	t_sim		*sim;
	long long	ready_at;

	sim = coder->sim;
	ready_at = get_ms_time() + sim->config.dongle_cooldown;
	pthread_mutex_lock(&sim->mutex);
	coder->left_dongle->occupied = 0;
	coder->right_dongle->occupied = 0;
	coder->left_dongle->avaliable_at = ready_at;
	coder->right_dongle->avaliable_at = ready_at;
	pthread_cond_broadcast(&sim->cond);
	pthread_mutex_unlock(&sim->mutex);
}
