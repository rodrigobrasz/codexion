/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 14:02:26 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/22 14:34:50 by rodcaeta         ###   ########.fr       */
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

static int	shares_dongle(t_coder *a, t_coder *b)
{
	return (a->left_dongle == b->left_dongle
		|| a->left_dongle == b->right_dongle
		|| a->right_dongle == b->left_dongle
		|| a->right_dongle == b->right_dongle);
}

int	pair_is_free(t_coder *coder)
{
	return (!coder->left_dongle->occupied
		&& !coder->right_dongle->occupied);
}

int	pair_is_turn(t_sim *sim, t_coder *coder)
{
	int	me;
	int	i;

	me = 0;
	while (me < sim->pending.size && sim->pending.items[me].coder != coder)
		me++;
	if (me == sim->pending.size)
		return (0);
	i = 0;
	while (i < sim->pending.size)
	{
		if (i != me && shares_dongle(coder, sim->pending.items[i].coder)
			&& check_before(&sim->pending.items[i], &sim->pending.items[me]))
			return (0);
		i++;
	}
	return (1);
}

int	pair_can_start(t_sim *sim, t_coder *coder)
{
	return (pair_is_turn(sim, coder)
		&& pair_is_free(coder)
		&& get_ms_time() >= pair_ready_at(coder));
}
