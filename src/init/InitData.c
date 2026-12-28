/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   InitData.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 17:23:02 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/27 21:33:45 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	init_ray(t_ray *ray)
{
	ray->pos_x = 0;
	ray->pos_y = 0;
	ray->dir_x = 0;
	ray->dir_y = 0;
	ray->offset_x = 0;
	ray->offset_y = 0;
	ray->delta_x = 0;
	ray->delta_y = 0;
	ray->hit_dist = 0;
	ray->x_step = 0;
	ray->y_step = 0;
	ray->screen_pos = 0;
	ray->side_hit = 0;
	ray->wall_height = 0;
	ray->wall_start = 0;
	ray->wall_end = 0;
	ray->wall_hit_point = 0;
}

void	init_empty_img(t_game *game, t_img *img, int w, int h)
{
	img->img = mlx_new_image(game->mlx, w, h);
	if (img->img == NULL)
		return ; //add malloc fail exit
	img->addr = (int *)mlx_get_data_addr(img->img, &img->bpp,
			&img->line_size, &img->endian);
	return ;
}
void	init_rg(t_rg *rg)
{
	rg->data = NULL;
	rg->bpp = 0;
	rg->ls = 0;
	rg->endian = 0;
	rg->step = 0.0;
	rg->pos = 0.0;
	rg->x = 0;
	rg->y = 0;
}

void	init_player(t_player *player)
{
	player->dir = '\0';
	player->pos_x = 0.0;
	player->pos_y = 0.0;
	player->dir_x = 0.0;
	player->dir_y = 0.0;
	player->plane_x = 0.0;
	player->plane_y = 0.0;
	player->move_x = 0;
	player->move_y = 0;
	player->rotate = 0;
	player->moved = 0;
}
void	init_img(t_img *img)
{
	img->img = NULL;
	img->addr = NULL;
	img->bpp = 0;
	img->line_size = 0;
	img->endian = 0;
}
void	init_game(t_game *game)
{
	game->mlx = NULL;
	game->window = NULL;
	game->map = NULL;
	game->no_path = NULL;
	game->so_path = NULL;
	game->we_path = NULL;
	game->ea_path = NULL;
	game->no_img = NULL;
	game->we_img = NULL;
	game->so_img = NULL;
	game->ea_img = NULL;
	game->f_hex = 0x0;
	game->c_hex = 0x0;
	game->frame_buff = NULL;
	game->f_color[0] = 0;
	game->f_color[1] = 0;
	game->f_color[2] = 0;
	game->c_color[0] = 0;
	game->c_color[1] = 0;
	game->c_color[2] = 0;
	init_ray(&game->ray);
	init_rg(&game->rg);
	init_player(&game->player);
	game->last_ts = 0;
	init_img(&game->frame);
}
