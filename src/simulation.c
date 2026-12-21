/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:36:56 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/21 13:35:18 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	run_simulation(t_sim *sim)
{
	int	i;
	int	status;

	set_start(sim);
	if (pthread_create(&sim->monitor_thread, NULL,
			monitor_routine, sim) != 0)
		return (1);
	sim->threads_created = 1;
	i = 0;
	while (i < sim->config.n_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL, coder_routine, &sim->coders[i]) != 0)
			break ;
		i++;
	}
	status = (i != sim->config.n_coders);
	if (status)
	{
		pthread_mutex_lock(&sim->mutex);
		sim->stopped = 1;
		pthread_mutex_unlock(&sim->mutex);
		thread_wakeup(sim);
	}
	pthread_join(sim->monitor_thread, NULL);
	while(i > 0)
		pthread_join(sim->coders[--i]. thread, NULL);
	return(status);
}
