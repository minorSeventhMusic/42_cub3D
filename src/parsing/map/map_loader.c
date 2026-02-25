/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_loader.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 16:25:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/24 16:07:24 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	process_fd_count(int fd)
{
	char	*line;
	int		count;
	int		started;
	int		seen_empty;
	int		res;

	count = 0;
	started = 0;
	seen_empty = 0;
	line = get_next_line(fd);
	while (line)
	{
		res = count_map_lines_process(line, &started, &seen_empty);
		if (res < 0)
		{
			free(line);
			return (-1);
		}
		if (res > 0)
			count++;
		free(line);
		line = get_next_line(fd);
	}
	return (count);
}

static int	count_map_lines(char *filename)
{
	int	fd;
	int	count;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (-1);
	count = process_fd_count(fd);
	close(fd);
	return (count);
}

static void	fill_grid(t_game *game, int fd)
{
	fill_grid_body(game, fd);
}

int	load_map_grid(t_game *game, char *filename)
{
	int		fd;

	game->map->height = count_map_lines(filename);
	if (game->map->height <= 0)
		return (1);
	game->map->grid = malloc(sizeof(char *) * (game->map->height + 1));
	if (!game->map->grid)
		return (1);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		free(game->map->grid);
		game->map->grid = NULL;
		return (1);
	}
	fill_grid(game, fd);
	close(fd);
	return (0);
}
