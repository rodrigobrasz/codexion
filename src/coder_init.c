/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 18:39:28 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/11 01:54:43 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_coder *create_dongles(int n)
{
	t_coder	*dongles;
	int 	i;

	i = 0;
	dongles = malloc(sizeof(t_coder) * n);
	if (!dongles)
		return (NULL);
	while (i < n)
	{
		if(pthread_mutex_init(dongles[i], NULL) != 0)
			return (free_coders(dongles, i), NULL);
		i++;
	}
	return (dongles);
}


t_coder *create_coders(pthread_mutex_t *dongles, int n)
{
	t_coder	*coders;
	int		i;

	printf("sa");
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
	return(coders);
}
