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
static void	extract_line(char **line, char **buffer);
static void	update_buffer(char **buffer);

char	*get_next_line(int fd)
{
	static char	*buffer[4096];
	char		*line;

	if ((BUFFER_SIZE <= 0) || (fd < 0))
	{
		free(buffer[fd]);
		buffer[fd] = NULL;
		return (NULL);
	}
	read_to_buffer(&buffer[fd], fd);
	if (!buffer[fd])
		return (NULL);
	line = NULL;
	extract_line(&line, &buffer[fd]);
	update_buffer(&buffer[fd]);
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
	read_count = 42;
	while ((read_count != 0) && (!get_newline_pos(*buffer)))
	{
		read_count = read(fd, tmp, BUFFER_SIZE);
		if (read_count == -1)
		{
			free(tmp);
			free(*buffer);
			*buffer = NULL;
			return ;
		}
		if (append_buffer(buffer, tmp, read_count) == 1)
			return ;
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
		{
			free(tmp);
			return (1);
		}
		(*buffer)[0] = '\0';
	}
	*buffer = ft_strjoin_free(*buffer, tmp);
	if (!(*buffer))
	{
		free(tmp);
		return (1);
	}
	return (0);
}

static void	extract_line(char **line, char **buffer)
{
	size_t	i;

	i = 0;
	if (!(*buffer)[i])
		return ;
	if (ft_strchr((*buffer), '\n'))
		*line = malloc(get_line_size(*buffer) + 2);
	else
		*line = malloc(get_line_size(*buffer) + 1);
	if (!(*line))
	{
		free(*buffer);
		*buffer = NULL;
		return ;
	}
	i = -1;
	while (((*buffer)[++i] != '\n') && ((*buffer)[i] != '\0'))
		(*line)[i] = (*buffer)[i];
	if ((*buffer)[i] == '\n')
	{
		(*line)[i] = (*buffer)[i];
		i++;
	}
	(*line)[i] = '\0';
}

static void	update_buffer(char **buffer)
{
	char	*updated_buffer;
	int		i;
	int		j;

	i = get_line_size(*buffer);
	if (!(*buffer) || !(*buffer)[i])
	{
		free(*buffer);
		*buffer = NULL;
		return ;
	}
	updated_buffer = malloc(ft_strlen(*buffer) - i + 1);
	if (!updated_buffer)
	{
		free(*buffer);
		*buffer = NULL;
		return ;
	}
	i++;
	j = 0;
	while ((*buffer)[i])
		updated_buffer[j++] = (*buffer)[i++];
	updated_buffer[j] = '\0';
	free(*buffer);
	*buffer = updated_buffer;
}
