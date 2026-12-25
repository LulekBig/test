/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parser_Utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 12:11:52 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/24 20:30:38 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	assign_rgb_values(t_game *game, char **rgbsplit, char fc)
{
	if (fc == 'f')
	{
		game->f_color[0] = ft_atoi(rgbsplit[0]);
		game->f_color[1] = ft_atoi(rgbsplit[1]);
		game->f_color[2] = ft_atoi(rgbsplit[2]);
	}
	if (fc == 'c')
	{
		game->c_color[0] = ft_atoi(rgbsplit[0]);
		game->c_color[1] = ft_atoi(rgbsplit[1]);
		game->c_color[2] = ft_atoi(rgbsplit[2]);
	}
}

void	parse_rgb(int fd, t_game *game)
{
	char	*line;
	char	**split;
	char	**rgbsplit;
	int		processed;

	line = get_next_line(fd);
	processed = 0;
	while (line && processed < 2)
	{
		if (!(ft_strlen(line) == 1 && line[0] == '\n'))
		{
			split = ft_split_s(line, WHITESPACE);
			rgbsplit = ft_split(split[1], ',');
			if (ft_match_string(split[0], F_ID))
				assign_rgb_values(game, rgbsplit, 'f');
			else if (ft_match_string(split[0], C_ID))
				assign_rgb_values(game, rgbsplit, 'c');
			free_2d_char_nullterm(rgbsplit);
			free_2d_char_nullterm(split);
			processed++;
		}
		if (processed < 2)
			line = realloc_line(line, fd);
	}
	free(line);
}

void	assign_links(char **split, t_game *game)
{
	if (ft_match_string(split[0], N_ID))
		game->no_path = ft_strdup(split[1]);
	if (ft_match_string(split[0], W_ID))
		game->we_path = ft_strdup(split[1]);
	if (ft_match_string(split[0], S_ID))
		game->so_path = ft_strdup(split[1]);
	if (ft_match_string(split[0], E_ID))
		game->ea_path = ft_strdup(split[1]);
}

void	parse_links(int fd, t_game *game)
{
	char	*line;
	char	**split;
	int		processed;

	line = get_next_line(fd);
	processed = 0;
	while (line && processed < 4)
	{
		if (!(ft_strlen(line) == 1 && line[0] == '\n'))
		{
			split = ft_split_s(line, WHITESPACE);
			assign_links(split, game);
			processed++;
			free_2d_char_nullterm(split);
		}
		if (processed < 4)
			line = realloc_line(line, fd);
	}
	free(line);
}

int	is_map_char(char c)
{
	if (c == FLOOR_CHAR || c == WALL_CHAR || c == EMPTY_CHAR
		|| c == P_N_CHAR || c == P_E_CHAR || c == P_S_CHAR
		|| c == P_W_CHAR || c == '\n')
		return (1);
	return (0);
}
