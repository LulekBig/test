/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   SyntaxChecker.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 15:54:36 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/24 20:30:46 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//checks the .ber file syntax. fd needs to be closed outside of the function
int	syntax_check(int fd)
{
	char	*line;
	int		i;
	int		param_count;

	i = 1;
	param_count = 1;
	line = get_next_line(fd);
	while (i < 7)
	{
		if (!(ft_strlen(line) == 1 && line[0] == '\n'))
		{
			if (!params_syntax_check(i, line))
				break ;
			i++;
		}
		line = realloc_line(line, fd);
		param_count++;
	}
	if (i > 6 && map_syntax_check(line, fd))
		return (1);
	else
	{
		free(line);
		return (print_syntax_error(i, param_count));
	}
}

int	file_syntax_valid(char *path)
{
	int	fd;

	fd = open(path, O_RDONLY);
	if (fd == -1)
	{
		print_error_generic("opening .ber file");
		return (0);
	}
	if (!syntax_check(fd))
	{
		exhaust_fd(fd);
		return (0);
	}
	else
	{
		exhaust_fd(fd);
		return (1);
	}
}
