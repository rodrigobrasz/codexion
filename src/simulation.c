/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:36:56 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/21 13:14:04 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	run_simulation(t_sim *sim)
{
	int	i;

	set_start(sim);
	i = 0;
	while (i < sim->config.n_coders && !pthread_create(&sim->coders[i].thread,
		NULL, coder_routine, &sim->coders[i]))
		i++;
	sim->threads_created = 1;
	if (!sim->monitor_started)
	{
		pthread_mutex_lock(&sim->mutex);
		sim->stopped = 1;
		pthread_mutex_unlock(&sim->mutex);
		thread_wakeup(sim);
	}
	else
		pthread_join(sim->monitor_thread, NULL);
	while (i > 0)
		pthread_join(sim->coders[--i].thread, NULL);
	return (!sim->monitor_started);
}
