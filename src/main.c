/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 16:37:09 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/27 02:22:58 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	main(int ac, char **av)
{
	int		status;
	t_game	game;

	if (ac != 2)
		return (1);
	init_game(&game);
	init_mlx(&game);
	status = read_file(av[1], &game);
	if (status)
	{
		dbg_print_game(&game);
	}
	else
		return (1);
	place_player(&game, &game.player);
	init_window(&game);
	render_raycast(&game);
	input_handler(&game);
	//mlx_loop_hook(game.mlx, engine_loop, &game);
	mlx_loop(game.mlx);
}
