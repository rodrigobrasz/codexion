/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:05:19 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/17 16:12:23 by rodcaeta         ###   ########.fr       */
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

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (!is_stopped(coder->sim))
}