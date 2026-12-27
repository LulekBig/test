/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MovePlayer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 22:20:54 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/27 02:19:09 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
//add deltatime for these
void move_forward(t_game *g, long long delta)
{
	double new_x;
	double new_y;

	new_x = g->player.pos_x + g->player.dir_x * (MOVE_SPEED * delta);
	new_y = g->player.pos_y + g->player.dir_y * (MOVE_SPEED * delta);
	validate_move(g, new_x, new_y);
}

void move_backwards(t_game *g, long long delta)
{
	double new_x;
	double new_y;

	new_x = g->player.pos_x - g->player.dir_x * (MOVE_SPEED * delta);
	new_y = g->player.pos_y - g->player.dir_y * (MOVE_SPEED * delta);
	validate_move(g, new_x, new_y);
}

void move_left(t_game *g, long long delta)
{
	double new_x;
	double new_y;

	new_x = g->player.pos_x + g->player.dir_y * (MOVE_SPEED * delta);
	new_y = g->player.pos_y - g->player.dir_x * (MOVE_SPEED * delta);
	validate_move(g, new_x, new_y);
}

void move_right(t_game *g, long long delta)
{
	double new_x;
	double new_y;

	new_x = g->player.pos_x - g->player.dir_y * (MOVE_SPEED * delta);
	new_y = g->player.pos_y + g->player.dir_x * (MOVE_SPEED * delta);
	validate_move(g, new_x, new_y);
}

void	move_player(t_game *game, long long delta)
{
	if (game->player.move_y == 1)
		move_forward(game, delta);
	if (game->player.move_y == -1)
		move_backwards(game, delta);
	if (game->player.move_x == 1)
		move_right(game, delta);
	if (game->player.move_x == -1)
		move_left(game, delta);
	if (game->player.rotate != 0)
		rotate_player(game, game->player.rotate, delta);
}