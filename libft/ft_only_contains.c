/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_only_contains.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:43:40 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/11 01:22:46 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	is_in_list(char c, char *list)
{
	int	i;

	i = 0;
	while (list[i])
	{
		if (list[i] == c)
			return (1);
		i++;
	}
	return (0);
}

int	ft_only_contains(char *str, char *allowed)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!is_in_list(str[i], allowed))
			return (0);
		i++;
	}
	return (1);
}
