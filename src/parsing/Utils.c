/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:02:22 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/24 20:30:52 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

size_t	char_2d_nullterm_len(char **c)
{
	int	i;

	i = 0;
	while (c[i])
		i++;
	return (i);
}

char	*realloc_line(char *line, int fd)
{
	if (line)
		free(line);
	return (get_next_line(fd));
}

void	init_rgb(int array[])
{
	int	i;

	i = 0;
	while (i < 3)
	{
		array[i] = 0;
		i++;
	}
}

t_game	*new_game(void)
{
	t_game	*rtn;

	rtn = malloc(sizeof(t_game));
	if (!rtn)
		return (NULL);
	rtn->mlx = mlx_init();
	if (!rtn->mlx)
	{
		free(rtn);
		return (NULL);
	}
	rtn->map = NULL;
	rtn->no_path = NULL;
	rtn->so_path = NULL;
	rtn->we_path = NULL;
	rtn->ea_path = NULL;
	rtn->no_img = NULL;
	rtn->so_img = NULL;
	rtn->we_img = NULL;
	rtn->ea_img = NULL;
	init_rgb(rtn->f_color);
	init_rgb(rtn->c_color);
	return (rtn);
}

void	dbg_print_game(t_game *game)
{
	int	i;

	i = 0;
	ft_printf("--- Game debug info ---\n");
	ft_printf("North texture: %s\n", game->no_path);
	ft_printf("West texture: %s\n", game->no_path);
	ft_printf("South texture: %s\n", game->no_path);
	ft_printf("East texture: %s\n", game->no_path);
	ft_printf("Floor RGB: [%d, %d, %d]\n", game->f_color[0],
		game->f_color[1], game->f_color[2]);
	ft_printf("Ceiling RGB: [%d, %d, %d]\n", game->c_color[0],
		game->c_color[1], game->c_color[2]);
	if (game->map)
		ft_printf("Map:\n");
	while (game->map && game->map[i])
	{
		ft_printf("%s\n", game->map[i]);
		i++;
	}
	ft_printf("------\n");
}
