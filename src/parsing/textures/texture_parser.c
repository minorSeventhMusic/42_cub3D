/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_parser.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 16:18:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/23 11:40:12 by cbotel           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	assign_texture(char **slot, char *path)
{
	if (*slot)
		return (1);
	*slot = path;
	return (0);
}

static int	is_valid_texture(char *path)
{
	int		fd;
	size_t	len;

	len = ft_strlen(path);
	if (len < 5 || ft_strncmp(path + len - 4, ".xpm", 4) != 0)
		return (0);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	close(fd);
	return (1);
}

static int	store_texture(char *id, char *path, t_game *game)
{
	if (!ft_strncmp(id, "NO", 3))
		return (assign_texture(&game->map->no_texture, path));
	if (!ft_strncmp(id, "SO", 3))
		return (assign_texture(&game->map->so_texture, path));
	if (!ft_strncmp(id, "WE", 3))
		return (assign_texture(&game->map->we_texture, path));
	if (!ft_strncmp(id, "EA", 3))
		return (assign_texture(&game->map->ea_texture, path));
	if (!ft_strncmp(id, "DO", 3))
		return (assign_texture(&game->map->door_texture, path));
	return (1);
}

int	parse_textures(char *line, t_game *game)
{
	char	*cursor;
	char	*path;
	char	id[3];

	if (!line || !game)
		return (1);
	trim_line_end(line);
	cursor = line;
	while (*cursor && is_space(*cursor))
		cursor++;
	if (!cursor[0] || !cursor[1])
		return (1);
	id[0] = cursor[0];
	id[1] = cursor[1];
	id[2] = '\0';
	cursor += 2;
	path = dup_trimmed_segment(cursor);
	if (!path)
		return (1);
	if (!is_valid_texture(path) || store_texture(id, path, game))
	{
		free(path);
		return (1);
	}
	return (0);
}
