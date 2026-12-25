/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Texturing.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 07:34:29 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/25 18:50:06 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	create_frame_buff(t_game *game)
{
	int	i;

	if (game->frame_buff)
		free_2d_ptr((void **)game->frame_buff);
	game->frame_buff = ft_calloc(WINDOW_H + 1, sizeof(int *));
	if (!game->frame_buff)
		return ; //add mem alloc fail exit
	i = 0;
	while (i < WINDOW_H)
	{
		game->frame_buff[i] = ft_calloc(WINDOW_W + 1, sizeof(int));
		if (!game->frame_buff[i])
			return ; //add mem alloc fail exit
		i++;
	}
}

void	setup_rendergroup(t_game *game, t_ray *ray, t_rg *rg)
{
	if (ray->side_hit == 0)
	{
		if (ray->dir_x < 0)
			rg->data = mlx_get_data_addr(game->we_img, &rg->bpp, &rg->ls, &rg->endian);
		else
			rg->data = mlx_get_data_addr(game->ea_img, &rg->bpp, &rg->ls, &rg->endian);
	}
	else
	{
		if (ray->dir_y > 0)
			rg->data = mlx_get_data_addr(game->so_img, &rg->bpp, &rg->ls, &rg->endian);
		else
			rg->data = mlx_get_data_addr(game->no_img, &rg->bpp, &rg->ls, &rg->endian);
	}
}

void	update_frame_buffer(t_game *game, t_rg *rg, t_ray *ray, int x)
{
	int	y;
	int	color;

	setup_rendergroup(game, ray, rg);
	rg->x = (int)(ray->wall_hit_point * WALL_SIZE);
	if ((ray->side_hit == 0 && ray->dir_x < 0)
		|| (ray->side_hit == 1 && ray->dir_y > 0))
		rg->x = WALL_SIZE - rg->x - 1;
	rg->step = 1.0 * WALL_SIZE / ray->wall_height;
	rg->pos = (ray->wall_start - WINDOW_H / 2 + ray->wall_height / 2) * rg->step;
	y = ray->wall_start;
	//ft_printf("%d %d %d\n", ray->wall_start, ray->wall_end, ray->wall_height);
	while (y < ray->wall_end)
	{
		
		rg->y = (int)rg->pos & (WALL_SIZE - 1);
		rg->pos += rg->step;
		color = rg->data[WALL_SIZE * rg->y + rg->x];
		ft_printf("%d\n", color);
		if (color > 0)
			game->frame_buff[y][x] = color;
		y++;
	}
}
