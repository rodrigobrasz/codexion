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
		return (release_dongle(first, coder->sim->config.dongle_cooldown), 1);
	log_state (coder->sim, coder->id, "has taken a dongle");
	return (0);
}

static void compile(t_coder *coder)
{
	t_sim *sim;

	sim = coder->sim;
	pthread_mutex_lock (&sim->mutex);
	coder->last_compile_start = get_ms_time();
	pthread_mutex_unlock (&sim->mutex);
	log_state(sim, coder->id, "is compiling");
	ft_sleep(sim, sim->config.time_to_compile);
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
	t_dongle	*first;
	t_dongle	*second;

	coder = (t_coder *)arg;
	if (coder->right_dongle == coder->left_dongle)
		return (single_coder(coder), NULL);
	first = coder->left_dongle;
	second = coder->right_dongle;
	if (first->id > second->id)
	{
		first = coder->right_dongle;
		second = coder->left_dongle;
	}
	while (!is_stopped(coder->sim))
	{
		if (take_both(coder, first, second))
			break ;
		compile(coder);
		release_dongle(first, coder->sim->config.dongle_cooldown);
		release_dongle(second, coder->sim->config.dongle_cooldown);
		log_state (coder->sim, coder->id, "is debugging");
		ft_sleep (coder->sim, coder->sim->config.time_to_debug);
		log_state(coder->sim, coder->id, "is refactoring");
		ft_sleep(coder->sim, coder->sim->config.time_to_refactor);
	}
	return (NULL);
}
