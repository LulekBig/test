/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 15:14:06 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/25 18:52:46 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//initial data setup for a raycast
void	set_ray_data(int x, t_ray *ray, t_player *player)
{
	new_ray(ray);
	ray->screen_pos = 2 * x / (double)WINDOW_W - 1;
	ray->dir_x = player->dir_x + player->plane_x * ray->screen_pos;
	ray->dir_y = player->dir_y + player->plane_y * ray->screen_pos;
	ray->pos_x = (int)player->pos_x;
	ray->pos_y = (int)player->pos_y;
	ray->delta_x = fabs(1 / ray->dir_x);
	ray->delta_y = fabs(1 / ray->dir_y);
}

//defining which direction the raycast is going go for the DDA algo
void	init_dda(t_ray *ray, t_player *player)
{
	if (ray->dir_x < 0)
	{
		ray->x_step = -1;
		ray->offset_x = (player->pos_x - ray->pos_x) * ray->delta_x;
	}
	else
	{
		ray->x_step = 1;
		ray->offset_x = (ray->pos_x + 1.0 - player->pos_x) * ray->delta_x;
	}
	if (ray->dir_y < 0)
	{
		ray->y_step = -1;
		ray->offset_y = (player->pos_y - ray->pos_y) * ray->delta_y; 
	}
	else
	{
		ray->y_step = 1;
		ray->offset_y = (ray->pos_x + 1.0 - player->pos_y) * ray->delta_y;
	}
}
//advances the ray square by square until wall hit.
//offset_x and offset_y dictate advance direction.
void	dda_loop(t_game *game, t_ray *ray)
{
	int	wall_hit;

	wall_hit = 0;
	while(!wall_hit)
	{
		if(ray->offset_x < ray->offset_y)
		{
			ray->offset_x += ray->delta_x;
			ray->pos_x += ray->x_step;
			ray->side_hit = 0;
		}
		else
		{
			ray->offset_y += ray->delta_y;
			ray->pos_y += ray->y_step;
			ray->side_hit = 1;
		}
		if(game->map[ray->pos_y][ray->pos_x] == WALL_CHAR)
			wall_hit = 1;
		//maybe else if for leaving map just in case ?
	}
}

void	calc_wall_height(t_ray *ray, t_player *player)
{
	if (ray->side_hit == 0)
		ray->hit_dist = ray->offset_x - ray->delta_x;
	else
		ray->hit_dist = ray->offset_y - ray->delta_y;
	ft_printf("x: {%d %d} y: {%d %d}\n", ray->offset_x, ray->delta_x, ray->offset_y, ray->delta_y);
	ray->wall_height = (int)(WINDOW_H / ray->hit_dist);
	ray->wall_start = (WINDOW_H / 2) - (ray->wall_height / 2);
	if (ray->wall_start < 0)
		ray->wall_start = 0;
	ray->wall_end = (WINDOW_H / 2) - (ray->wall_height / 2);
	if (ray->wall_end >= WINDOW_H)
		ray->wall_end = WINDOW_H - 1;
	if (ray->side_hit == 0)
		ray->wall_hit_point = player->pos_y + ray->hit_dist * ray->dir_y;
	else
		ray->wall_hit_point = player->pos_x + ray->hit_dist * ray->dir_x;
	ray->wall_hit_point = floor(ray->wall_hit_point);
}

int	raycast_screen(t_player *player, t_game *game)
{
	t_ray	ray;
	int		x;

	x = 0;
	ray = game->ray;
	while (x < WINDOW_W)
	{
		set_ray_data(x, &ray, player);
		init_dda(&ray, player);
		dda_loop(game, &ray);
		calc_wall_height(&ray, player);
		update_frame_buffer(game, &game->rg, &ray, x);
		x++;
	}
	/*int	i = 0;
	int j = 0;
	while (game->frame_buff[i])
	{
		while (game->frame_buff[i][j])
		{
			ft_printf("%d ", game->frame_buff[i][j]);
			j++;
		}
		ft_printf("\n");
		i++;
	}*/
	return (0);
}