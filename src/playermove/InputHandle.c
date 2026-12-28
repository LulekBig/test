/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   InputHandle.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 13:05:28 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/28 12:50:11 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	get_key_down(int key, t_game *game)
{
	if (key == XK_w)
		game->player.move_y += 1;
	if (key == XK_a)
		game->player.move_x -= 1;
	if (key == XK_s)
		game->player.move_y -= 1;
	if (key == XK_d)
		game->player.move_x += 1;
	if (key == XK_Right)
		game->player.rotate += 1;
	if (key == XK_Left)
		game->player.rotate -= 1;
	return (0);
}

int	get_key_up(int key, t_game *game)
{
	if (key == XK_Escape)
		clean_and_exit(game, 0);
	if (key == XK_w)
		game->player.move_y -= 1;
	if (key == XK_a)
		game->player.move_x += 1;
	if (key == XK_s)
		game->player.move_y += 1;
	if (key == XK_d)
		game->player.move_x -= 1;
	if (key == XK_Right)
		game->player.rotate -= 1;
	if (key == XK_Left)
		game->player.rotate += 1;
	return (0);
}

void	input_handler(t_game *game)
{
	mlx_hook(game->window, KeyPress, KeyPressMask, get_key_down, game);
	mlx_hook(game->window, KeyRelease, KeyReleaseMask, get_key_up, game);
	return ;
}
