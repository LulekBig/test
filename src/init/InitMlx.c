/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   InitMlx.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 16:48:51 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/25 17:10:49 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return ; //exit
}

void	init_window(t_game *game)
{
	game->window = mlx_new_window(game->mlx, WINDOW_W, WINDOW_H, "Cub3D");
	if (!game->window)
		return ; //same
}