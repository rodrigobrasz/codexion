/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 15:42:16 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/17 15:36:43 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int is_stopped(t_sim *sim)
{
	int stop;

	ptread_mutex_lock(&sim->mutex);
	stop = sim->stopped;
	pthread_mutex_unlock(&sim->mutex);
	return (stop);
}

static int	check_coders(t_sim *sim, int *finish)
{
	int			i;
	int			burn;
	long long	now;

	now = get_ms_time();
	i = 0;
	burn = 0;
	*finish = 1;
	while(i < sim->config.n_coders)
	{
		if (sim->coders[i].compile_count < sim->config.n_compiles_requiered)
			*finish = 0;
		if (!burn && now - sim->coders[i].last_compile_start
			>= sim->config.time_to_burnout)
			burn = sim->coders[i].id;
		i++;
	}
	return (burn);
}

int check_stop(t_sim *sim)
{
	int	burn;
	int	finish;
	int stop;

	pthread_mutex_unlock(&sim->mutex);
	if(!sim->stopped)
	{
		burn = check_coders(sim, &finish);
		if (burn && !finish)
			log_burnout(sim, burn);
		sim->stopped = (burn || finish);
	}
	stop = sim->stopped;
	pthread_mutex_unlock(&sim->mutex);
	return (stop);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		i;
	sim = (t_sim*)arg;
	while(!check_stop(sim))
		usleep(500);
	i = 0;
	while(i < sim->config.n_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
	return (NULL);
}

void	thread_wakeup(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.n_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthrad_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
	
}