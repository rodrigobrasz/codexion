/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 18:39:28 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/16 17:41:55 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int	init_dongle(t_dongle *dongle, int id, int capacity)
{
	dongle->id = id;
	dongle->occupied = 0;
	dongle->avaliable_at = 0;
	if(heap_init(&dongle->heap, capacity))
		return (1);
	if (pthread_mutex_init(&dongle->mutex, NULL) != 0)
		return (heap_clean(&dongle->heap), 1);
	if (pthread_cond_init(&dongle->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&dongle->mutex);
		heap_clean(&dongle->heap);
		return (1);
	}
	return (0);
}


t_dongle *create_dongles(int n)
{
	t_dongle	*dongles;
	int			i;

	if (n <= 0)
		return (NULL);
	dongles = malloc(sizeof(t_dongle) * n);
	if (!dongles)
		return (NULL);
	i = 0;
	while(i < n)
	{
		if (init_dongle(&dongles[i], i + 1, n))
			return (free_dongles(dongles, i), NULL);
		i++;
	}
	return (dongles);
}


t_coder *create_coders(t_dongle *dongles, int n)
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

void	print_array(t_coder *coders, t_dongle *dongles, int n)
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