/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   SyntaxChecks.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:13:03 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/24 20:30:49 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//returns 0 if not img path, 1-4 if it is NESW respectively
static int	is_img_path(char *line)
{
	char	**split;
	int		rtn;

	rtn = 0;
	split = ft_split_s(line, WHITESPACE);
	if (char_2d_nullterm_len(split) != 2)
		rtn = 0;
	else if (ft_match_string(split[0], N_ID))
		rtn = 1;
	else if (ft_match_string(split[0], E_ID))
		rtn = 2;
	else if (ft_match_string(split[0], S_ID))
		rtn = 3;
	else if (ft_match_string(split[0], W_ID))
		rtn = 4;
	free_2d_char_nullterm(split);
	return (rtn);
}

static int	check_rgb_format(char *rgb)
{
	char	**split;
	int		i;

	i = 0;
	split = ft_split_s(rgb, ",");
	if (char_2d_nullterm_len(split) != 3)
	{
		free_2d_char_nullterm(split);
		return (0);
	}
	while (i < 3)
	{
		if (!ft_isposnumber_s(split[i]))
		{
			free_2d_char_nullterm(split);
			return (0);
		}
		i++;
	}
	free_2d_char_nullterm(split);
	return (1);
}

// returns 0 if not, 5 if floor and 6 if ceiling
static int	is_rgb(char *line)
{
	char	**split;
	int		rtn;

	rtn = 0;
	split = ft_split_s(line, WHITESPACE);
	if (char_2d_nullterm_len(split) != 2)
	{
		free_2d_char_nullterm(split);
		return (0);
	}
	if (ft_match_string(split[0], F_ID))
		rtn = 5;
	if (ft_match_string(split[0], C_ID))
		rtn = 6;
	if (!check_rgb_format(split[1]))
		rtn = 0;
	free_2d_char_nullterm(split);
	return (rtn);
}

int	params_syntax_check(int index, char *line)
{
	if (index < 5)
	{
		if (is_img_path(line) == index)
			return (1);
		else
			return (0);
	}
	else
	{
		if (is_rgb(line) == index)
			return (1);
		else
			return (0);
	}
}

int	map_syntax_check(char *line, int fd)
{
	int	found_valid_map_line;

	found_valid_map_line = 0;
	if (!line)
		return (0);
	while (line && ft_strlen(line) == 1 && line[0] == '\n')
		line = realloc_line(line, fd);
	while (line && ft_only_contains(line, MAP_CHARS))
	{
		if (!found_valid_map_line)
			found_valid_map_line = 1;
		line = realloc_line(line, fd);
	}
	while (line && ft_strlen(line) == 1 && line[0] == '\n')
		line = realloc_line(line, fd);
	if (!line && found_valid_map_line)
		return (1);
	else
		return (0);
}
