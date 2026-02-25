/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_loader_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 18:34:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/11 18:34:00 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_map_start(char *line)
{
	size_t	i;

	i = 0;
	while (line[i] && is_space(line[i]))
		i++;
	return (line[i] == '1' || line[i] == '0' || line[i] == '2');
}

int	count_map_lines_process(char *line, int *started, int *seen_empty)
{
	if (!*started)
		*started = is_map_start(line);
	if (*started)
	{
		trim_line_end(line);
		if (line[0] == '\0')
		{
			*seen_empty = 1;
			return (0);
		}
		if (*seen_empty)
			return (-1);
		return (1);
	}
	return (0);
}

static void	normalize_tabs(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == '\t')
			s[i] = ' ';
		i++;
	}
}

static void	handle_started_line(t_game *game, char *line, int *index)
{
	trim_line_end(line);
	if (line[0] != '\0')
	{
		normalize_tabs(line);
		game->map->grid[*index] = line;
		(*index)++;
	}
	else
		free(line);
}

void	fill_grid_body(t_game *game, int fd)
{
	char	*line;
	int		index;
	int		started;

	index = 0;
	started = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (!started && is_map_start(line))
			started = 1;
		if (started)
			handle_started_line(game, line, &index);
		else
			free(line);
		line = get_next_line(fd);
	}
	game->map->grid[index] = NULL;
}
