/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aaycan <aaycan@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 21:48:58 by aaycan            #+#    #+#             */
/*   Updated: 2026/12/01 21:49:28 by aaycan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char			*get_next_line(int fd);
const char		*get_newline_pos(char *str);
char			*ft_strjoin_free(char *str, char *other_str);
size_t			ft_strlen(char *str);
const char		*ft_strchr(const char *str, int c);
size_t			get_line_size(char *str);

#endif
