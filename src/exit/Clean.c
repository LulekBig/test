/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 08:59:12 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/28 12:50:01 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"


void	free_paths(t_game *game)
{
	if (game->no_path)
		free(game->no_path);
	if (game->so_path)
		free(game->so_path);
	if (game->we_path)
		free(game->we_path);
	if (game->ea_path)
		free(game->ea_path);
}

void	free_imgs(t_game *game)
{
	if (!game->mlx)
		return ;
	if(game->no_img)
		mlx_destroy_image(game->mlx, game->no_img);
	if(game->so_img)
		mlx_destroy_image(game->mlx, game->so_img);
	if(game->ea_img)
		mlx_destroy_image(game->mlx, game->ea_img);
	if(game->we_img)
		mlx_destroy_image(game->mlx, game->we_img);
	if (game->frame.img)
		mlx_destroy_image(game->mlx, game->frame.img);
}

void	free_game(t_game *game)
{
	if (game->mlx && game->window)
		mlx_destroy_window(game->mlx, game->window);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		mlx_loop_end(game->mlx);
		free(game->mlx);
	}
	free_paths(game);
	free_imgs(game);
	free_2d_ptr((void **)game->map);
}

void	clean_and_exit(t_game *game, int code)
{
	free_game(game);
	exit(code);
}