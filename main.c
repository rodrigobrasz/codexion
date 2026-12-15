/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:34:39 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/15 14:13:19 by rodcaeta         ###   ########.fr       */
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

	if (config->n_coders == -1 || config->n_compiles_requiered == -1
		|| config->dongle_cooldown == -1 || config->dongle_cooldown == -1
		|| config->time_to_burnout == -1 || config->time_to_compile == -1
		|| config->time_to_debug == -1 || config->time_to_refactor == -1)
		return(1);

	if (argv[8] == "fifo")
		config->scheduler = 0;
	else if (argv[8] == "EDF")
		config->scheduler = 1;

		return (0);
}

int	main(int argc, char **argv)
{
	t_config		config;
	pthread_mutex_t	*dongles;
	t_coder			*coders;

	if (argc != 9)
		return(fprintf(stderr, "%s", ARG_ERROR), 0);
	if (parse_config(&config, argv))
		return (fprintf(stderr, "%s", INT_ERROR), 1);
	dongles = create_dongles(config.n_coders);
	if (!dongles)
		return(1);
	coders = create_coders(dongles, config.n_coders);
	if (!coders)
		return(free_dongles(dongles, config.n_coders), 1);
	free(coders);
	free_dongles(dongles, config.n_coders);
	return (0);
}
