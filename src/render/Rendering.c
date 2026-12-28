/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 10:15:54 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/27 23:14:32 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"


void	set_frame_buff(int	**buff)
{
	int	i;
	int	j;

	i = 0;
	while (i < WINDOW_H)
	{
		j = 0;
		while (j < WINDOW_W)
		{
			buff[i][j] = -1;
			j++;
		}
		i++;
	}
}

void	set_pixel_color(t_img *img, int x, int y, int color)
{
	int	px_index;

	px_index = y * (img->line_size / 4) + x;
	img->addr[px_index] = color;
}
void	init_buffer(t_game *game)
{
	int	i;
	
	if (game->frame_buff)
		free_2d_ptr((void**)game->frame_buff);
	game->frame_buff = ft_calloc(WINDOW_H + 1, sizeof(int *));
	if (!game->frame_buff)
		return ; //exit
	i = 0;
	while (i < WINDOW_H)
	{
		game->frame_buff[i] = ft_calloc(WINDOW_W + 1, sizeof(int));
		if (!game->frame_buff[i])
			return ; //exit
		i++;
	}
	set_frame_buff(game->frame_buff);
}

void	fill_frame_px(t_game *game, t_img *img, int x, int y)
{
	if (game->frame_buff[y][x] != -1)
		set_pixel_color(img, x, y, game->frame_buff[y][x]);
	else if (y < WINDOW_H / 2)
		set_pixel_color(img, x, y, game->c_hex);
	else if (y < WINDOW_H - 1)
		set_pixel_color(img, x, y, game->f_hex);
}

void	render_frame(t_game *game)
{
	int		x;
	int		y;

	game->frame.img = NULL;
	init_empty_img(game, &game->frame, WINDOW_W, WINDOW_H);
	y = 0;
	while (y < WINDOW_H)
	{
		x = 0;
		while (x < WINDOW_W)
		{
			fill_frame_px(game, &game->frame, x, y);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(game->mlx, game->window, game->frame.img, 0, 0);
	mlx_destroy_image(game->mlx, game->frame.img);
}

void	render_raycast(t_game *game)
{
	init_buffer(game);
	init_ray(&game->ray);
	raycast_screen(&game->player, game);
	render_frame(game);
}
