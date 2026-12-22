/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:34:39 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/22 14:16:57 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./include/codexion.h"

int	parse_config(t_config *config, char **argv)
{
	config->n_coders = int_check(argv[1]);
	config->time_to_burnout = int_check(argv[2]);
	config->time_to_compile = int_check(argv[3]);
	config->time_to_debug = int_check(argv[4]);
	config->time_to_refactor = int_check(argv[5]);
	config->n_compiles_requiered = int_check(argv[6]);
	config->dongle_cooldown = int_check(argv[7]);
	config->scheduler = argv[8];
	if (config->n_coders <= 0 || config->n_coders >= 200
		|| config->time_to_burnout <= 0
		|| config->time_to_compile <= 0 || config->time_to_debug <= 0
		|| config->time_to_refactor <= 0
		|| config->n_compiles_requiered <= 0
		|| config->dongle_cooldown < 0)
		return (1);
	if (strcmp (config->scheduler, "fifo") != 0
		&& strcmp (config->scheduler, "edf") != 0
		&& strcmp(config->scheduler, "lifo") != 0)
		return (1);
	return (0);
}

static int	init_scheduler(t_sim *sim)
{
	if (pthread_mutex_init(&sim->mutex, NULL) != 0)
		return (1);
	if (heap_init(&sim->pending, sim->config.n_coders) != 0)
		return (pthread_mutex_destroy(&sim->mutex), 1);
	if (pthread_cond_init(&sim->cond, NULL) != 0)
	{
		heap_clean(&sim->pending);
		pthread_mutex_destroy(&sim->mutex);
		return (1);
	}
	return (0);
}

static void	clean_scheduler(t_sim *sim)
{
	pthread_cond_destroy(&sim->cond);
	heap_clean(&sim->pending);
	pthread_mutex_destroy(&sim->mutex);
}

int	main(int argc, char **argv)
{
	t_sim	sim;
	int		status;

	memset(&sim, 0, sizeof(sim));
	if (argc != 9)
		return (fprintf(stderr, "%s", ARG_ERROR), EXIT_FAILURE);
	if (parse_config(&sim.config, argv))
		return (print_config_error(), EXIT_FAILURE);
	sim.dongles = create_dongles(sim.config.n_coders);
	if (!sim.dongles)
		return (EXIT_FAILURE);
	sim.coders = create_coders(&sim, sim.dongles, sim.config.n_coders);
	if (!sim.coders || init_scheduler(&sim))
		return (free(sim.coders),
			free_dongles(sim.dongles, sim.config.n_coders), EXIT_FAILURE);
	status = run_simulation(&sim);
	clean_scheduler(&sim);
	free(sim.coders);
	free_dongles(sim.dongles, sim.config.n_coders);
	return (status);
}
