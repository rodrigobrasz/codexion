/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:36:56 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/22 07:49:50 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int	starting_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.n_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
			break ;
		i++;
	}
	return (i);
}

static void	break_simulation(t_sim *sim)
{
	pthread_mutex_unlock(&sim->mutex);
	sim->stopped = 1;
	pthread_mutex_unlock(&sim->mutex);
	thread_wakeup(sim);
}

static void	join_coders(t_sim *sim, int i)
{
	while (i > 0)
		pthread_join(sim->coders[--i].thread, NULL);
}

int	run_simulation(t_sim *sim)
{
	int	created;

	set_start(sim);
	if (pthread_create(&sim->monitor_thread, NULL,
			monitor_routine, sim) != 0)
		return (1);
	sim->threads_created = 1;
	created = starting_coders(sim);
	if (created != sim->config.n_coders)
		break_simulation(sim);
	pthread_join(sim->monitor_thread, NULL);
	join_coders(sim, created);
	return (created != sim->config.n_coders);
}
