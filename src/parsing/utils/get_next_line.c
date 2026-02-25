/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/03 18:25:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/09 16:35:00 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "get_next_line_utils.h"

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 1024
#endif

/* maintain buffer at file scope so we can clean it up on fatal parse errors */
static char	*g_buffer;

static char	*extract_line(char **buffer)
{
	char	*newline;
	char	*line;
	char	*remaining;

	if (!*buffer)
		return (NULL);
	newline = gnl_strchr(*buffer, '\n');
	if (newline)
	{
		line = gnl_dup_segment(*buffer, newline - *buffer + 1);
		if (!line)
			return (NULL);
		remaining = ft_strdup(newline + 1);
		free(*buffer);
		*buffer = remaining;
		return (line);
	}
	line = ft_strdup(*buffer);
	free(*buffer);
	*buffer = NULL;
	return (line);
}

static ssize_t	read_into_buffer(int fd, char **buffer)
{
	char	*chunk;
	ssize_t	bytes;

	chunk = malloc(BUFFER_SIZE + 1);
	if (!chunk)
		return (-1);
	bytes = read(fd, chunk, BUFFER_SIZE);
	while (bytes > 0)
	{
		chunk[bytes] = '\0';
		*buffer = gnl_join_and_replace(*buffer, chunk);
		if (!*buffer)
			break ;
		if (gnl_strchr(*buffer, '\n'))
			break ;
		bytes = read(fd, chunk, BUFFER_SIZE);
	}
	free(chunk);
	return (bytes);
}

char	*get_next_line(int fd)
{
	ssize_t		status;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	status = read_into_buffer(fd, &g_buffer);
	if (status < 0 || !g_buffer)
	{
		free(g_buffer);
		g_buffer = NULL;
		return (NULL);
	}
	return (extract_line(&g_buffer));
}

void	gnl_cleanup(void)
{
	if (g_buffer)
	{
		free(g_buffer);
		g_buffer = NULL;
	}
}
