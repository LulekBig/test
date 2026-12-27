/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   InitPlayer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:03:33 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/25 19:23:57 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	orientante_ns(t_player *pl)
{
	if (pl->dir == P_N_CHAR)
	{
		pl->dir_x = 0;
		pl->dir_y = -1;
		pl->plane_x = 0.66;
		pl->plane_y = 0;
	}
	else if (pl->dir == P_S_CHAR)
	{
		pl->dir_x = 0;
		pl->dir_y = 1;
		pl->plane_x = -0.66;
		pl->plane_y = 0;
	}
	else
		return ;
}

void orientante_ew(t_player *pl)
{
	if (pl->dir == P_E_CHAR)
	{
		pl->dir_x = 1;
		pl->dir_y = 0;
		pl->plane_x = 0;
		pl->plane_y = 0.66;
	}
	else if (pl->dir == P_W_CHAR)
	{
		pl->dir_x = -1;
		pl->dir_y = 0;
		pl->plane_x = 0;
		pl->plane_y = -0.66;
	}
	else
		return ;
}
void	orientante_player(t_player *player)
{
	orientante_ns(player);
	orientante_ew(player);
}

void	place_player(t_game *game, t_player *player)
{
	int	i;
	int	j;

	i = 0;
	while (game->map[i])
	{
		j = 0;
		while (game->map[i][j])
		{
			if (game->map[i][j] == P_N_CHAR || game->map[i][j] == P_E_CHAR
			|| game->map[i][j] == P_S_CHAR || game->map[i][j] == P_W_CHAR)
			{
				player->dir = game->map[i][j];
				player->pos_x = j + 0.5;
				player->pos_y = i + 0.5;
				game->map[i][j] = FLOOR_CHAR;
				orientante_ns(player);
				orientante_ew(player);
				return ;
			}
			j++;
		}
		i++;
	}
}
