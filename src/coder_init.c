/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 18:39:28 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/13 13:08:44 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

pthread_mutex_t *create_dongles(int n)
{
	pthread_mutex_t	*dongles;
	int 	i;

	dongles = malloc(sizeof(pthread_mutex_t) * n);
	if (!dongles)
		return (NULL);
	i = 0;
	while (i < n)
	{
		if(pthread_mutex_init(&dongles[i], NULL) != 0)
			return (free_dongles(dongles, i), NULL);
		i++;
	}
	return (dongles);
}


t_coder *create_coders(pthread_mutex_t *dongles, int n)
{
	t_coder	*coders;
	int		i;

	coders = malloc(sizeof(t_coder) * n);
	if (!coders)
		return (NULL);
	i = 0;
	while(i < n)
	{
		coders[i].id = i + 1;
		coders[i].left_dongle = &dongles[i];
		coders[i].right_dongle = &dongles[(i + 1) % n];
		i++;
	}
	print_array(coders, dongles, n);
	return(coders);
}

void	print_array(t_coder *coders, pthread_mutex_t *dongles, int n)
{
	int i;

	i = 0;
	while(i < n)
	{
		printf("coder %d\n left: %d, right: %d\n", coders[i].id,
		(int)(coders[i].left_dongle - dongles),
		(int)(coders[i].right_dongle - dongles));
		i++;
	}
}