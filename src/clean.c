/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:09:36 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/14 12:31:31 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	free_dongles(pthread_mutex_t *dongles, int n)
{
	while(n > 0)
	{
		n--;
		pthread_mutex_destroy(&dongles[n]);
	}
	free(dongles);
}