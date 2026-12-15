/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_clean.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 15:42:07 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/15 16:04:37 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	heap_clean(t_heap *heap)
{
	if (!heap)
		return ;
	free(heap->items);
	heap->capacity = 0;
	heap->size = 0;
	heap->items = NULL;
}