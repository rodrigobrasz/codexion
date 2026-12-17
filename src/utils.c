/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodcaeta <rodcaeta@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:05:19 by rodcaeta          #+#    #+#             */
/*   Updated: 2026/12/17 11:53:26 by rodcaeta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

long long get_ms_time(void)
{
	struct timeval now;

	gettimeofday(&now, NULL);
	return((long long)now.tv_sec * 1000 + now.tv_usec / 1000);
}