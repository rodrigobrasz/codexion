/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:05:19 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/22 07:50:30 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

long long	get_ms_time(void)
{
	struct timeval	now;

	gettimeofday(&now, NULL);
	return ((long long)now.tv_sec * 1000 + now.tv_usec / 1000);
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

void	ft_sleep(t_sim *sim, int ms)
{
	long long	res;

	res = get_ms_time() + ms;
	while (!is_stopped(sim) && get_ms_time() < res)
		usleep(500);
}

void	print_config_error(void)
{
	fprintf(stderr, "Invalid configuration: ");
	fprintf(stderr, "number of coders must be less than 200, ");
	fprintf(stderr, "expected positive numeric values ");
	fprintf(stderr, "(cooldown may be zero) and scheduler fifo and edf\n");
}
