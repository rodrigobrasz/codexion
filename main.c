/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:34:39 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/16 19:44:46 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./include/codexion.h"


int parse_config(t_config *config, char **argv)
{
	config->n_coders = int_check(argv[1]);
	config->time_to_burnout = int_check(argv[2]);
	config->time_to_compile = int_check(argv[3]);
	config->time_to_debug = int_check(argv[4]);
	config->time_to_refactor = int_check(argv[5]);
	config->n_compiles_requiered = int_check(argv[6]);
	config->dongle_cooldown = int_check(argv[7]);
	config->scheduler = argv[8];

	if (config->n_coders <= 0 || config->time_to_burnout <= 0
		|| config->time_to_compile <= 0 || config->time_to_debug <= 0
		|| config->time_to_refactor <= 0
		|| config->n_compiles_requiered <= 0
		|| config->dongle_cooldown < 0)
		return(1);
	if (strcmp(config->scheduler, "fifo") != 0
		&& strcmp(config->scheduler, "edf") != 0)
		return (1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_config		config;
	t_dongle	*dongles;
	t_coder			*coders;

	if (argc != 9)
		return(fprintf(stderr, "%s", ARG_ERROR), EXIT_FAILURE);
	if (parse_config(&config, argv))
		return (fprintf(stderr, "Invalid configuration: expected positive numeric values"
								" (cooldown may be zero) and scheduler fifo or edf\n"),
								EXIT_FAILURE);
	dongles = create_dongles(config.n_coders);
	if (!dongles)
		return(EXIT_FAILURE);
	coders = create_coders(dongles, config.n_coders);
	if (!coders)
		return(free_dongles(dongles, config.n_coders), EXIT_FAILURE);
	free(coders);
	free_dongles(dongles, config.n_coders);
	return (0);
}
