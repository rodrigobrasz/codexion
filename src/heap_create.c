/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_create.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 15:42:02 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/15 16:18:21 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	heap_init(t_heap *heap, int capacity)
{
	if (!heap)
		return (1);
	heap->items = NULL;
	heap->capacity = 0;
	heap->size = 0;
	if (heap->capacity <= 0)
		return (1);
	heap->capacity = capacity;
	heap->items = malloc(sizeof(heap->items) * capacity);
	if (!heap->items)
		return (1);
	return (0);
}
