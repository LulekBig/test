/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Read_File.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 06:22:59 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/24 20:30:44 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	read_file(char *path, t_game *rtn)
{
	if (!ft_endswith(path, ".cub"))
	{
		print_error_custom(ERR_FILE_TYPE);
		del_game(rtn);
		return (0);
	}
	if (!file_syntax_valid(path))
	{
		del_game(rtn);
		return (0);
	}
	if (!parse_file(path, rtn))
	{
		del_game(rtn);
		return (0);
	}
	if (!data_valid(rtn))
	{
		del_game(rtn);
		return (0);
	}
	return (1);
}
