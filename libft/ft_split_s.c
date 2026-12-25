/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_s.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 14:34:18 by damarcin          #+#    #+#             */
/*   Updated: 2026/02/12 14:53:42 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	is_splitter(char c, char *splitters)
{
	int	i;

	i = 0;
	while (splitters[i])
	{
		if (splitters[i] == c)
			return (1);
		i++;
	}
	return (0);
}

static int	ft_countwords(const char *str, char *splitters)
{
	int	words;
	int	i;

	i = 0;
	words = 0;
	while (str[i])
	{
		if (is_splitter(str[i], splitters))
			i++;
		else
		{
			words++;
			while (str[i] && !is_splitter(str[i], splitters))
				i++;
		}
	}
	return (words);
}

static char	**cleanup(char **s, int i)
{
	while (i >= 0)
	{
		free(s[i]);
		i++;
	}
	free(s);
	return (NULL);
}

static int	wordlen(const char *s, char *splitters)
{
	int	i;

	i = 0;
	while (s[i] && !is_splitter(s[i], splitters))
		i++;
	return (i);
}

char	**ft_split_s(char const *s, char *splitters)
{
	char	**rtn;
	int		i;

	if (!splitters || !splitters[0])
		return (NULL);
	i = 0;
	rtn = malloc (sizeof(char *) * (ft_countwords(s, splitters) + 1));
	if (!rtn)
		return (NULL);
	while (*s)
	{
		if (is_splitter(*s, splitters))
			s++;
		else
		{
			rtn[i] = ft_substr(s, 0, wordlen(s, splitters));
			if (!rtn[i])
				return (cleanup(rtn, i));
			s += wordlen(s, splitters);
			i++;
		}
	}
	rtn[i] = NULL;
	return (rtn);
}
