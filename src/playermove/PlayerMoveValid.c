/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PlayerMoveValid.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 22:22:46 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/27 23:10:45 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	is_move_valid(t_game *game, double x, double y)
{
	if ((int)x < 1 || (int)y < 1)
		return (0);
	if ((size_t)y >= (char_2d_nullterm_len(game->map) - 1)
		|| (size_t)x >= (size_t)ft_strlen(game->map[(int)y]) - 1)
		return (0);
	if (game->map[(int)y][(int)x] != '0')
		return (0);
	return (1);
}

void	validate_move(t_game *game, double new_x, double new_y)
{
	if (is_move_valid(game, new_x, game->player.pos_y))
		game->player.pos_x = new_x;
	if (is_move_valid(game, game->player.pos_x, new_y))
		game->player.pos_y = new_y;
}
