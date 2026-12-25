/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DataUtils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 05:32:47 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/24 20:30:31 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

char	**char_2d_dup(char **array)
{
	char	**rtn;
	int		i;

	i = 0;
	rtn = malloc(sizeof(char *) * (char_2d_nullterm_len(array) + 1));
	if (!rtn)
		return (NULL);
	while (array[i])
	{
		rtn[i] = ft_strdup(array[i]);
		i++;
	}
	rtn[i] = NULL;
	return (rtn);
}
