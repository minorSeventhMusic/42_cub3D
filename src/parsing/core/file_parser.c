/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_parser.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/03 18:30:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/23 14:11:40 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	validate_filename(char *filename)
{
	size_t	len;
	char	*ext;

	if (!filename)
		return (1);
	len = ft_strlen(filename);
	if (len < 5)
		return (1);
	ext = filename + len - 4;
	if (ft_strncmp(ext, ".cub", 4) != 0)
		return (1);
	return (0);
}

static int	is_texture_line(char *line)
{
	return (starts_with_token(line, "NO ") || starts_with_token(line, "SO ")
		|| starts_with_token(line, "WE ") || starts_with_token(line, "EA ")
		|| starts_with_token(line, "DO "));
}

static int	is_color_line(char *line)
{
	return (starts_with_token(line, "F ") || starts_with_token(line, "C "));
}

static void	parse_identifiers(int fd, t_game *game)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		if (is_texture_line(line) && parse_textures(line, game))
		{
			free(line);
			parse_error_exit(game, "Invalid texture line");
		}
		else if (is_color_line(line) && parse_colors(line, game))
		{
			free(line);
			parse_error_exit(game, "Invalid color line");
		}
		free(line);
		line = get_next_line(fd);
	}
}

int	parse_file(char *filename, t_game *game)
{
	int	fd;

	if (validate_filename(filename))
		parse_error_exit(game, "Invalid file: must be a .cub file");
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		parse_error_exit(game, "Could not open map file");
	parse_identifiers(fd, game);
	close(fd);
	if (load_map_grid(game, filename))
		parse_error_exit(game, "Failed to parse map grid");
	return (0);
}
