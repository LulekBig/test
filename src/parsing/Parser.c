/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 10:28:48 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/26 10:52:42 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

char	**char_2d_dup_plusone(char **str)
{
	int		i;
	int		len;
	char	**rtn;

	i = 0;
	len = char_2d_nullterm_len(str);
	rtn = malloc(sizeof(char *) * (len + 2));
	if (!rtn)
		return (NULL);
	while (i < len)
	{
		rtn[i] = ft_strdup(str[i]);
		i++;
	}
	rtn[i] = NULL;
	rtn[i + 1] = NULL;
	return (rtn);
}

char	**add_map_line(char **map, char *line)
{
	char	**rtn;
	int		len;

	if (!map)
	{
		rtn = malloc(sizeof(char **) * 2);
		if (!rtn)
			return (NULL);
		rtn[0] = ft_strdup_c(line, '\n');
		rtn[1] = NULL;
		return (rtn);
	}
	else
	{
		len = char_2d_nullterm_len(map);
		rtn = char_2d_dup_plusone(map);
		rtn[len] = ft_strdup_c(line, '\n');
		free_2d_char_nullterm(map);
		return (rtn);
	}
}

//returns 1 if no error occured, 0 if error encountered. prints own errors
int	parse_file(char *path, t_game *rtn)
{
	int		fd;
	char	*line;

	fd = open (path, O_RDONLY);
	if (fd == -1)
	{
		print_error_generic(ERR_OPEN_FILE);
		return (0);
	}
	parse_links(fd, rtn);
	parse_rgb(fd, rtn);
	rtn->f_hex = rbg_to_hex(rtn->f_color);
	rtn->c_hex = rbg_to_hex(rtn->c_color);
	line = get_next_line(fd);
	while (ft_strlen(line) == 1 && line[0] == '\n')
		line = realloc_line(line, fd);
	while (line && !(ft_strlen(line) == 1 && line[0] == '\n'))
	{
		rtn->map = add_map_line(rtn->map, line);
		line = realloc_line(line, fd);
	}
	free(line);
	exhaust_fd(fd);
	return (1);
}
