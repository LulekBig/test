/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 17:32:30 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/24 20:30:27 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	free_2d_char_nullterm(char **c)
{
	int	i;

	i = 0;
	while (c[i])
	{
		free(c[i]);
		i++;
	}
	free(c);
}

void	free_2d_ptr(void **ptr)
{
	int	i;

	i = 0;
	while (ptr[i])
	{
		free(ptr[i]);
		i++;
	}
	if (ptr)
	{
		free(ptr);
		ptr = NULL;
	}
}

void	del_mlx_img(void *mlx, void *img)
{
	mlx_destroy_image(mlx, img);
	img = NULL;
}

void	del_game(t_game *game)
{
	if (game->map)
		free_2d_char_nullterm(game->map);
	if (game->no_path)
		free(game->no_path);
	if (game->so_path)
		free(game->so_path);
	if (game->we_path)
		free(game->we_path);
	if (game->ea_path)
		free(game->ea_path);
	if (game->no_img)
		del_mlx_img(game->mlx, game->no_img);
	if (game->so_img)
		del_mlx_img(game->mlx, game->so_img);
	if (game->we_img)
		del_mlx_img(game->mlx, game->we_img);
	if (game->ea_img)
		del_mlx_img(game->mlx, game->ea_img);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	free(game);
}

//used to prevent leak of gnl's static line buffer
void	exhaust_fd(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
}
