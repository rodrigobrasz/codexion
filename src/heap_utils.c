/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 15:42:04 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/15 17:48:25 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"


void	node_swap(t_node *a, t_node *b);
{
	t_node	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	sift_up(t_heap *heap, int i);
{
	int parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
	}
}

void	sift_down();

int		heap_push();

void	heap_pop();