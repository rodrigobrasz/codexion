/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:05:19 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/20 16:12:40 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

long long get_ms_time(void)
{
	struct timeval now;

	gettimeofday(&now, NULL);
	return((long long)now.tv_sec * 1000 + now.tv_usec / 1000);
}

void	set_start(t_sim *sim)
{
	int	i;

	i = 0;
	sim->started_at = get_ms_time();
	while (i < sim->config.n_coders)
	{
		sim->coders[i].last_compile_start = sim->started_at;
		i++;
	}
}

void ft_sleep(t_sim *sim, int ms)
{
	long long res;

	res = get_ms_time() + ms;
	while (!is_stopped(sim) && get_ms_time() < res)
		usleep(500);
}

static long long get_priority(t_coder *coder)
{
	if (strcmp(coder->sim->config.scheduler, "edf") != 0)
		return (0);
	return (coder->last_compile_start + coder->sim->config.time_to_burnout);
}
