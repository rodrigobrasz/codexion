/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 15:42:04 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/22 14:36:51 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	node_swap(t_node *a, t_node *b)
{
	t_node	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

static void	sift_down(t_heap *heap, int i)
{
	int	best;
	int	right;

	while (2 * i + 1 < heap->size)
	{
		best = 2 * i + 1;
		right = best + 1;
		if (right < heap->size
			&& check_before(&heap->items[right], &heap->items[best]))
			best = right;
		if (check_before(&heap->items[best], &heap->items[i]))
		{
			node_swap(&heap->items[i], &heap->items[best]);
			i = best;
		}
		else
			break ;
	}
}

static void	sift_up(t_heap *heap, int i)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!check_before(&heap->items[i], &heap->items[parent]))
			break ;
		node_swap(&heap->items[i], &heap->items[parent]);
		i = parent;
	}
}

int	queue_push(t_heap *heap, t_coder *coder, long priority)
{
	int	i;

	if (!heap || !coder || heap->size >= heap->capacity)
		return (1);
	i = heap->size;
	heap->items[i].coder = coder;
	heap->items[i].priority = priority;
	heap->items[i].ticket = heap->next_ticket++;
	heap->size++;
	sift_up(heap, i);
	return (0);
}

void	queue_remove(t_heap *heap, t_coder *coder)
{
	int	i;

	i = 0;
	while (i < heap->size && heap->items[i].coder != coder)
		i++;
	if (i == heap->size)
		return ;
	heap->size--;
	if (i == heap->size)
		return ;
	heap->items[i] = heap->items[heap->size];
	sift_down(heap, i);
	sift_up(heap, i);
}
