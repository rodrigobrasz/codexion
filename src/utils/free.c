/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:09:36 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/11 00:17:40 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	free_dongles(pthread_mutex_t *dongles, int n)
{
	while(n-- > 0)
		pthread_mutex_destroy(&dongles[n]);
	free(dongles);
}