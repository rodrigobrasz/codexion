/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:36:56 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/17 16:10:38 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	run_simulation(t_sim *sim)
{
	int	i;

	i = 0;
	set_start(sim);
	i = 0;
	while (i < sim->config.n_coders
		&& pthread_create(&sim->coders[i].thread), NULL, coder_routine)
}