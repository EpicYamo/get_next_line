/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aaycan <aaycan@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 21:48:52 by aaycan            #+#    #+#             */
/*   Updated: 2026/12/01 21:54:42 by aaycan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strjoin_free(char *str, char *other_str)
{
	char	*new_str;
	int		i;
	int		j;

	new_str = malloc(ft_strlen(str) + ft_strlen(other_str) + 1);
	if (!new_str)
	{
		free(str);
		return (NULL);
	}
	i = 0;
	while (str[i] != '\0')
	{
		new_str[i] = str[i];
		i++;
	}
	j = 0;
	while (other_str[j] != '\0')
		new_str[i++] = other_str[j++];
	new_str[i] = '\0';
	free(str);
	return (new_str);
}

size_t	ft_strlen(char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

const char	*ft_strchr(const char *str, int c)
{
	int				i;
	unsigned char	tmp;

	if (!str)
		return (NULL);
	tmp = (unsigned char)c;
	i = 0;
	while (str[i] && (str[i] != tmp))
		i++;
	if (str[i] == tmp)
		return ((char *)&str[i]);
	return (NULL);
}

char	*ft_strdup_from(char *str, size_t start)
{
	char	*dup;
	size_t	i;

	if (!str[start])
		return (NULL);
	dup = malloc(ft_strlen(str + start) + 1);
	if (!dup)
		return (NULL);
	i = -1;
	while (str[start + ++i])
		dup[i] = str[start + i];
	dup[i] = '\0';
	return (dup);
}
