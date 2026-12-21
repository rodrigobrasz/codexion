/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:09:36 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/16 17:43:05 by rodcaeta         ###   ########.fr       */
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
