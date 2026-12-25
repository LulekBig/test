/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 10:35:34 by damarcin          #+#    #+#             */
/*   Updated: 2026/11/16 17:24:26 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_extract_line(char *start)
{
	int		i;
	char	*rtn;

	if (!start || !start[0])
		return (NULL);
	i = 0;
	while (start[i] && start[i] != '\n')
		i++;
	if (start[i] == '\n')
		i++;
	rtn = malloc(sizeof(char) * i + 1);
	if (!rtn)
		return (NULL);
	i = 0;
	while (start[i] && start[i] != '\n')
	{
		rtn[i] = start[i];
		i++;
	}
	if (start[i] == '\n')
		rtn[i++] = '\n';
	rtn[i] = '\0';
	return (rtn);
}

char	*ft_move_start(char	*line)
{
	char	*tmp;
	int		i;
	int		j;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	if (line[i] == '\0')
	{
		free(line);
		return (NULL);
	}
	i += (line[i] == '\n');
	tmp = malloc(gnl_strlen(line) - i + 1);
	if (!tmp)
		return (NULL);
	j = 0;
	while (line[i + j])
	{
		tmp[j] = line[i + j];
		j++;
	}
	tmp[j] = '\0';
	free(line);
	return (tmp);
}

char	*cleanup(char *rtn, char *line)
{
	free(rtn);
	free(line);
	return (NULL);
}

char	*get_next_line(int fd)
{
	char		*rtn;
	int			bytes_read;
	static char	*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	rtn = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!rtn)
		return (NULL);
	bytes_read = 1;
	while (!(gnl_strchr(line, '\n')) && bytes_read != 0)
	{
		bytes_read = read(fd, rtn, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			line = cleanup(rtn, line);
			return (NULL);
		}
		rtn[bytes_read] = '\0';
		line = line_join(line, rtn);
	}
	free(rtn);
	rtn = ft_extract_line(line);
	line = ft_move_start(line);
	return (rtn);
}
