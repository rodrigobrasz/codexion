/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:09:36 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/26 09:13:18 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	free_dongles(t_dongle *dongles, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		heap_clean (&dongles[i].heap);
		pthread_cond_destroy (&dongles[i].cond);
		pthread_mutex_destroy (&dongles[i].mutex);
		i++;
	}
	free (dongles);
}

void	heap_clean(t_heap *heap)
{
	if (!heap)
		return ;
	free(heap->items);
	heap->capacity = 0;
	heap->items = NULL;
	heap->size = 0;
	heap->next_ticket = 0;
}
