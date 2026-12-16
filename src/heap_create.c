/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_create.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 15:42:02 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/16 14:43:53 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	heap_init(t_heap *heap, int capacity)
{
	if (!heap || capacity <= 0)
		return (1);
	heap->items = malloc(sizeof(t_node) * capacity);
	if (!heap->items)
		return (1);
	heap->capacity = capacity;
	heap->size = 0;
	heap->next_ticket = 0;
	return (0);
}

int	check_before(t_node *a, t_node *b)
{
	if (a->priority != b->priority)
		return (a->priority < b->priority);
	return (a->ticket < b->ticket);
}
