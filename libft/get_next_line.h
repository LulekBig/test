/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damarcin <damarcin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 11:52:32 by damarcin          #+#    #+#             */
/*   Updated: 2026/11/16 17:24:41 by damarcin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

size_t	gnl_strlen(char	*str);
char	*gnl_strchr(char *s, int c);
char	*line_join(char *start, char *buff);
char	*ft_join(char *dest, char *s1, char *s2);
char	*ft_extract_line(char *start);
char	*ft_move_start(char	*start);
char	*get_next_line(int fd);

#endif
