/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RotatePlayer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:50:58 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/27 23:11:17 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	rotate_cam(t_game *game, double step)
{
	double		tmp;
	t_player	*p;

	p = &game->player;
	tmp = p->dir_x;
	p->dir_x = p->dir_x * cos(step) - p->dir_y * sin(step);
	p->dir_y = tmp * sin(step) + p->dir_y * cos(step);
	tmp = p->plane_x;
	p->plane_x = p->plane_x * cos(step) - p->plane_y * sin(step);
	p->plane_y = tmp * sin(step) + p->plane_y * cos(step);
	return (0);
}
int	rotate_player(t_game *game, double dir, float delta)
{
	double	step;

	step = TURN_SPEED * dir * delta;
	return (rotate_cam(game, step));
}
