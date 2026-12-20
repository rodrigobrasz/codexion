/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 15:42:09 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/20 15:56:18 by rodcaeta         ###   ########.fr       */
/*                                                                            */	
/* ************************************************************************** */

#include "../include/codexion.h"

static void single_coder(t_coder *coder)
{
	if (take_dongle(coder->left_dongle, coder))
		return ;
	log_state(coder->sim, coder->id, "has taken a dongle");
	while (!is_stopped(coder->sim))
		usleep (500);
}

static int take_both(t_coder *coder, t_dongle *first, t_dongle *second)
{
	if (take_dongle(first, coder))
		return (1);
	log_state(coder->sim, coder->id, "has taken a dongle");
	if (take_dongle(second, coder))
		return (release_dongle(first, coder), 1);
	log_state (coder->sim, coder->id, "haas tanken a dongle");
}

static void compile(t_coder *coder)
{
	t_sim *sim;

	sim = coder->sim;
	pthread_mutex_lock (&sim->mutex);
	coder->last_compile_start = get_ms_time();
	pthread_mutex_unlock (&sim->mutex);
	log_state(sim, coder->id, "is compiling");
	ft_sleep(sim, &sim->config.time_to_compile);
	pthread_mutex_lock(&sim->mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&sim->mutex);
}

static	int can_take(t_dongle *dongle, t_coder *coder)
{
	return (!dongle->occupied
		&& dongle->heap.items[0].coder == coder
		&& get_ms_time() >= dongle->avaliable_at);
}

void	*coder_routine(void *arg)
{
	t_coder		*coder;
	t_dongle	*right;
	t_dongle	*left;

	coder = (t_coder *)arg;
	if (coder->right_dongle == coder->left_dongle)
		return (single_coder(coder), NULL);
}