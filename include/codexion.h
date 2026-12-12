/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:37:51 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/11 02:14:17 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef	CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <stdio.h>
# include <limits.h>
# include <stdlib.h>
# include <string.h>

# define ARG_ERROR "Wrong number of arguments: Expected 9 arguments"
# define INT_ERROR "Invalid Number"
# define SCHEDULER "fifo"

typedef struct	s_config
{
	int			n_coders;
	int			time_to_burnout;
	int			time_to_compile;
	int			time_to_debug;
	int			time_to_refactor;
	int			n_compiles_requiered;
	int			dongle_cooldown;
	char		*scheduler;
}				t_config;


typedef struct		s_coders
{
	int				id;
	pthread_mutex_t	*right_dongle;
	pthread_mutex_t	*left_dongle;
}					t_coder;

//parse
void parse_param(int argc, char *argv);
int int_check(const char *str);

void	free_dongles(pthread_mutex_t *dongles, int n);
t_coder *create_coders(pthread_mutex_t *dongles, int n);
t_coder *create_dongles(int n);


#endif
