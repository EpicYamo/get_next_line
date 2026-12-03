/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aaycan <aaycan@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 21:49:01 by aaycan            #+#    #+#             */
/*   Updated: 2026/12/01 21:51:43 by aaycan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <unistd.h>

static void	read_to_buffer(char **buffer, int fd);
static int	append_buffer(char **buffer, char *tmp, int read_count);
static void	split_stash(char **line, char **buffer);

char	*get_next_line(int fd)
{
	static char	*buffer[4096];
	char		*line;

	if ((fd < 0) || (fd > 4095))
		return (NULL);
	if (BUFFER_SIZE <= 0)
	{
		free(buffer[fd]);
		buffer[fd] = NULL;
		return (NULL);
	}
	read_to_buffer(&buffer[fd], fd);
	if (!buffer[fd] || !*buffer[fd])
	{
		free(buffer[fd]);
		buffer[fd] = NULL;
		return (NULL);
	}
	line = NULL;
	split_stash(&line, &buffer[fd]);
	return (line);
}

static void	read_to_buffer(char **buffer, int fd)
{
	char	*tmp;
	int		read_count;

	tmp = malloc(BUFFER_SIZE + 1);
	if (!tmp)
	{
		free(*buffer);
		*buffer = NULL;
		return ;
	}
	while (!ft_strchr(*buffer, '\n'))
	{
		read_count = read(fd, tmp, BUFFER_SIZE);
		if (read_count == -1)
		{
			free(tmp);
			free(*buffer);
			*buffer = NULL;
			return ;
		}
		if ((append_buffer(buffer, tmp, read_count) == 1) || !read_count)
			break ;
	}
	free(tmp);
}

static int	append_buffer(char **buffer, char *tmp, int read_count)
{
	tmp[read_count] = '\0';
	if (!(*buffer))
	{
		*buffer = malloc(1);
		if (!(*buffer))
			return (1);
		(*buffer)[0] = '\0';
	}
	*buffer = ft_strjoin_free(*buffer, tmp);
	if (!(*buffer))
		return (1);
	return (0);
}

static void	split_stash(char **line, char **buffer)
{
	const char	*nl;
	char		*new;
	size_t		cut;
	size_t		i;

	nl = ft_strchr(*buffer, '\n');
	cut = ft_strlen(*buffer);
	if (nl)
		cut = nl - (*buffer) + 1;
	*line = malloc(cut + 1);
	if (!*line)
	{
		free(*buffer);
		*buffer = NULL;
		return ;
	}
	i = -1;
	while (++i < cut)
		(*line)[i] = (*buffer)[i];
	(*line)[i] = '\0';
	new = ft_strdup_from(*buffer, cut);
	free(*buffer);
	*buffer = new;
}
