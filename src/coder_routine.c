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

static void	single_coder(t_coder *coder)
{
	if (take_dongle(coder->left_dongle, coder))
		return ;
	log_state(coder->sim, coder->id, "has taken a dongle");
	while (!is_stopped(coder->sim))
		usleep (500);
}

static int	both(t_coder *coder, t_dongle *first, t_dongle *second)
{
	if (take_dongle(first, coder))
		return (1);
	if (take_dongle(second, coder))
		return (release_dongle(first, coder->sim->config.dongle_cooldown), 1);
	start_log_compile(coder->sim, coder);
	return (0);
}

static void	compile(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	pthread_mutex_lock (&sim->mutex);
	coder->last_compile_start = get_ms_time();
	pthread_mutex_unlock (&sim->mutex);
	ft_sleep(sim, sim->config.time_to_compile);
	pthread_mutex_lock (&sim->mutex);
	coder->compile_count++;
	pthread_mutex_unlock (&sim->mutex);
}

static void	debug_caller(t_coder *coder)
{
	int	cooldown;

	cooldown = coder->sim->cooldown;
	release_dongle(first, coder->sim->config.dongle_cooldown);
	release_dongle(second, coder->sim->config.dongle_cooldown);
	log_state (coder->sim, coder->id, "is debugging");
	ft_sleep (coder->sim, coder->sim->config.time_to_debug);
	log_state(coder->sim, coder->id, "is refactoring");
	ft_sleep(coder->sim, coder->sim->config.time_to_refactor);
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
		if (both(coder, first, second))
			break ;
		compile(coder);
		debug_caller(coder);
	}
	return (NULL);
}
