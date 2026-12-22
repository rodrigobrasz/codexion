/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 14:02:26 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/22 14:08:06 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

long long	pair_ready_at(t_coder *coder)
{
	long long	ready_at;

	ready_at = coder->left_dongle->avaliable_at;
	if (coder->right_dongle->avaliable_at > ready_at)
		ready_at = coder->right_dongle->avaliable_at;
	return (ready_at);
}

int	pair_is_free(t_coder *coder)
{
	return (!coder->left_dongle->occupied
		&& !coder->right_dongle->occupied);
}

int	pair_is_turn(t_sim *sim, t_coder *coder)
{
	return (sim->pending.size > 0
		&& sim->pending.items[0].coder == coder);
}

int	pair_can_start(t_sim *sim, t_coder *coder)
{
	return (pair_is_turn(sim, coder)
		&& pair_is_free(coder)
		&& get_ms_time() >= pair_ready_at(coder));
}
