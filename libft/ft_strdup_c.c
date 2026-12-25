/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup_c.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 14:25:47 by damarcin          #+#    #+#             */
/*   Updated: 2026/12/08 10:23:27 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlen_c(const char *c, const char stopper)
{
	size_t	i;

	i = 0;
	while (c[i] && c[i] != stopper)
		i++;
	return (i);
}

char	*ft_strdup_c(const char *s, const char stopper)
{
	char	*rtn;
	int		i;

	i = 0;
	rtn = malloc(sizeof(char) * (ft_strlen_c(s, stopper) + 1));
	if (!rtn)
		return (NULL);
	while (s[i] && s[i] != stopper)
	{
		rtn[i] = s[i];
		i++;
	}
	rtn[i] = '\0';
	return (rtn);
}
