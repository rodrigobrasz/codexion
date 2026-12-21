/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logs.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 14:08:02 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/20 16:07:53 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	log_burnout(t_sim *sim, int coder_id)
{
	printf ("%lld %d burned out\n", get_ms_time() - sim->started_at, coder_id);
}

void	log_state(t_sim *sim, int id, const char *msg)
{
	pthread_mutex_lock (&sim->mutex);
	if (!sim->stopped)
		printf("%lld %d %s\n", get_ms_time() - sim->started_at, id, msg);
	pthread_mutex_unlock (&sim->mutex);
}

void	log_compile(t_coder *coder)
{
	t_sim		*sim;
	long long	time;

	sim = coder->sim;
	pthread_mutex_lock (&sim->mutex);
	if (!sim->stopped)
	{
		coder->last_compile_start = get_ms_time();
		time = coder->last_compile_start - sim->started_at;
		printf("%lld %d has taken a dongle\n", time, coder->id);
		printf("%lld %d has taken a dongle\n", time, coder->id);
		printf("%lld %d is compiling\n", time, coder->id);
	}
	pthread_mutex_unlock(&sim->mutex);
}

void	start_log_compile(t_sim *sim, t_coder *coder)
{
	long long	now;

	pthread_mutex_lock (&sim->mutex);
	if (!sim->stopped)
	{
		now = get_ms_time();
		coder->last_compile_start = now;
		printf ("%lld %d has taken a dongle\n",
			now - sim->started_at, coder->id);
		printf ("%lld %d has taken a dongle\n",
			now - sim->started_at, coder->id);
		printf ("%lld %d is compiling\n",
			now - sim->started_at, coder->id);
	}
	pthread_mutex_unlock(&sim->mutex);
}
