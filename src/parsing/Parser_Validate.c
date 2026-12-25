/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parser_Validate.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:27:42 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/24 20:30:40 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	has_player(char **map)
{
	int	i;
	int	j;
	int	player_found;

	j = 0;
	player_found = 0;
	while (map[j])
	{
		i = 0;
		while (map[j][i])
		{
			if (map[j][i] == P_N_CHAR || map[j][i] == P_E_CHAR
				|| map[j][i] == P_S_CHAR || map[j][i] == P_W_CHAR)
				player_found++;
			i++;
		}
		j++;
	}
	if (player_found == 1)
		return (1);
	print_error_custom(ERR_MAP_PLAYER);
	return (0);
}

int	validate_rgb(t_game *game)
{
	int	i;

	i = 0;
	while (i < 3)
	{
		if (game->f_color[i] > 255 || game->f_color[i] < 0)
		{
			print_error_custom(ERR_RGB_MAX);
			return (0);
		}
		i++;
	}
	i = 0;
	while (i < 3)
	{
		if (game->c_color[i] > 255 || game->c_color[i] < 0)
		{
			print_error_custom(ERR_RGB_MAX);
			return (0);
		}
		i++;
	}
	return (1);
}

int	map_flood_error(char **map, int x, int y)
{
	if (x < 0 || y < 0 || !map[y] || x > (int)ft_strlen(map[y]))
		return (1);
	if (map[y][x] == EMPTY_CHAR)
		return (1);
	if (map[y][x] == WALL_CHAR || map[y][x] == FLOOD_CHAR)
		return (0);
	if (ft_is_in_str(map[y][x], MAP_CHARS))
		map[y][x] = FLOOD_CHAR;
	if (map_flood_error(map, x, y - 1)
		|| map_flood_error(map, x + 1, y - 1)
		|| map_flood_error(map, x - 1, y - 1)
		|| map_flood_error(map, x + 1, y)
		|| map_flood_error(map, x - 1, y)
		|| map_flood_error(map, x, y + 1)
		|| map_flood_error(map, x - 1, y + 1)
		|| map_flood_error(map, x + 1, y + 1))
		return (1);
	return (0);
}

int	map_error(char **map)
{
	int	flooded;
	int	i;
	int	j;

	flooded = 0;
	j = 0;
	while (map[j])
	{
		i = 0;
		while (map[j][i])
		{
			if (ft_is_in_str(map[j][i], FLOODABLE_CHARS))
			{
				if (flooded)
					return (1);
				if (!map_flood_error(map, i, j))
					flooded = 1;
				else
					return (1);
			}
			i++;
		}
		j++;
	}
	return (0);
}

int	data_valid(t_game *game)
{
	char	**tmp_map;

	if (!validate_rgb(game))
		return (0);
	if (!has_player(game->map))
		return (0);
	tmp_map = char_2d_dup(game->map);
	if (!tmp_map)
		return (print_error_generic("parsing file"));
	if (map_error(tmp_map))
	{
		free_2d_char_nullterm(tmp_map);
		print_error_custom(ERR_MAP_FORMAT);
		return (0);
	}
	if (!verify_images(game))
	{
		free_2d_char_nullterm(tmp_map);
		return (0);
	}
	free_2d_char_nullterm(tmp_map);
	return (1);
}
