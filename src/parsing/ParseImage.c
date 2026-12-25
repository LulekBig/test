/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ParseImage.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 07:41:57 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/24 20:31:25 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	parse_img(char *path, void **rtn, t_game *game)
{
	int	read_x;
	int	read_y;

	read_x = 0;
	read_y = 0;
	if (!ft_endswith(path, ".xpm"))
	{
		return (0);
	}
	*rtn = mlx_xpm_file_to_image(game->mlx, path, &read_x, &read_y);
	if (!*rtn)
	{
		print_error_generic("opening image texture");
		return (0);
	}
	if (read_x != WALL_SIZE || read_y != WALL_SIZE)
	{
		mlx_destroy_image(game->mlx, *rtn);
		*rtn = NULL;
		print_error_custom(ERR_TEXTURE_SIZE);
		return (0);
	}
	return (1);
}

int	verify_images(t_game *game)
{
	if (!parse_img(game->no_path, &game->no_img, game))
		return (0);
	if (!parse_img(game->so_path, &game->so_img, game))
		return (0);
	if (!parse_img(game->we_path, &game->we_img, game))
		return (0);
	if (!parse_img(game->ea_path, &game->ea_img, game))
		return (0);
	return (1);
}
