/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 16:30:23 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/24 20:30:33 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	print_error_generic(char *prefix)
{
	ft_printf("Error occured while %s: ", prefix);
	perror("");
	write(1, "\n", 1);
	return (1);
}

void	print_error_custom(char *error)
{
	ft_putstr_fd("Error: ", 2);
	ft_putstr_fd(error, 2);
	ft_putstr_fd("\n", 2);
}

int	print_syntax_error(int i, int line)
{
	ft_putstr_fd(ERR, 2);
	ft_putstr_fd(ERR_SEPARATOR, 2);
	if (i == 7)
	{
		ft_putstr_fd(ERR_SYNTAX_MAP, 2);
		ft_putchar_fd('\n', 2);
		return (0);
	}
	ft_putstr_fd(ERR_SYNTAX, 2);
	if (i == 1)
		ft_putstr_fd(ERR_SYNTAX_N, 2);
	if (i == 2)
		ft_putstr_fd(ERR_SYNTAX_E, 2);
	if (i == 3)
		ft_putstr_fd(ERR_SYNTAX_S, 2);
	if (i == 4)
		ft_putstr_fd(ERR_SYNTAX_W, 2);
	if (i == 5)
		ft_putstr_fd(ERR_SYNTAX_F, 2);
	if (i == 6)
		ft_putstr_fd(ERR_SYNTAX_C, 2);
	ft_putstr_fd(ERR_SYNTAX_LINE, 2);
	ft_putnbr_fd(line, 2);
	ft_putchar_fd('\n', 2);
	return (0);
}
