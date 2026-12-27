/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Engine.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 00:13:59 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/27 02:21:50 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	engine_loop(t_game *game)
{
	float	delta;
	long long	ms;

	ms = get_microseconds();
	if (game->last_ts == 0)
		delta = 0;
	else
		delta = (ms - game->last_ts) / 1000000;
	move_player(game, delta);
	render_raycast(game);
	return (0);
}
