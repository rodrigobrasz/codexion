/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 15:42:09 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/22 14:35:20 by rodcaeta         ###   ########.fr       */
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

static void	compile(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	ft_sleep(sim, sim->config.time_to_compile);
	pthread_mutex_lock(&sim->mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&sim->mutex);
}

static void	debug_caller(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	release_pair(coder);
	log_state(sim, coder->id, "is debugging");
	ft_sleep(sim, sim->config.time_to_debug);
	log_state(sim, coder->id, "is refactoring");
	ft_sleep(sim, sim->config.time_to_refactor);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->right_dongle == coder->left_dongle)
		return (single_coder(coder), NULL);
	if (coder->id % 2 == 0)
		usleep(1000);
	while (!is_stopped(coder->sim))
	{
		if (take_pair(coder))
			break ;
		compile(coder);
		debug_caller(coder);
	}
	return (NULL);
}
