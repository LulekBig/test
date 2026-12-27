/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:06:38 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/26 23:07:24 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
 
 #include "../include/cub3d.h"

long long get_microseconds(void)
{
    struct timeval tv;

    gettimeofday(&tv, NULL);
    return ((long long)tv.tv_sec * 1000000LL + tv.tv_usec);
}