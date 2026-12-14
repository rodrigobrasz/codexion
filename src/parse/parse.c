/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:42:21 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/12 16:08:54 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/codexion.h"

//o numero de parametros sao 9 todos ints

//parametros:
//number_of_coders time_to_burnout time_to_compile time_to_debug
//time_to_refactor number_of_compiles_required dongle_cooldown scheduler

int	int_check(const char *str)
{
	long	res;
	int		i;

	i = 0;
	res = 0;
	if (str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		res = res * 10 + (str[i] - '0');
		if (res < 0 || res > INT_MAX)
			return (-1);
		i++;
	}
	return ((int)res);
}
