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
	printf("%lld %d burned out\n", get_ms_time() - sim->started_at, coder_id);
}

void	log_state(t_sim *sim, int id, const char *msg)
{
	pthread_mutex_lock(&sim->mutex);
	if (!sim->stopped)
		printf("%lld %d %s\n", get_ms_time() - sim->started_at, id, msg);
	pthread_mutex_unlock(&sim->mutex);
}