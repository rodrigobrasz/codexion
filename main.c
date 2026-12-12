/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:34:39 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/11 02:14:17 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	if (argc != 9)
		return(fprintf(stderr, "%s", ARG_ERROR), 0);
	t_config	config;

	config.n_coders = int_check(argv[1]);
	config.time_to_burnout = int_check(argv[2]);
	config.time_to_compile = int_check(argv[3]);
	config.time_to_debug = int_check(argv[4]);
	config.time_to_refactor = int_check(argv[5]);
	config.n_compiles_requiered = int_check(argv[6]);
	config.dongle_cooldown = int_check(argv[7]);

	if (config.n_coders == -1 || config.n_compiles_requiered == -1
		|| config.dongle_cooldown == -1 || config.dongle_cooldown == -1
		|| config.time_to_burnout == -1 || config.time_to_compile == -1
		|| config.time_to_debug == -1 || config.time_to_refactor == -1)
		return(fprintf(stderr, "%s", INT_ERROR), 1);
	return (0);
	int	i;

	i = 0;
	while (i < config.n_coders)
	{
		
	}
}
