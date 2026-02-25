/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_parser.c                                 :+:      :+:    :+:   */
/*                                                +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>        +#+  +:+       +#+        */
/*                                            +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 16:20:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/09 16:20:00 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	skip_spaces(char **cursor)
{
	while (**cursor && is_space(**cursor))
		(*cursor)++;
}

static int	parse_component(char **cursor, int *value)
{
	int	number;

	skip_spaces(cursor);
	if (!(**cursor >= '0' && **cursor <= '9'))
		return (1);
	number = 0;
	while (**cursor >= '0' && **cursor <= '9')
	{
		number = number * 10 + (**cursor - '0');
		(*cursor)++;
	}
	if (number < 0 || number > 255)
		return (1);
	*value = number;
	return (0);
}

static int	parse_rgb_values(char **cursor, int rgb[3])
{
	int	index;

	index = 0;
	while (index < 3)
	{
		if (parse_component(cursor, &rgb[index]))
			return (1);
		if (index < 2)
		{
			skip_spaces(cursor);
			if (**cursor != ',')
				return (1);
			(*cursor)++;
		}
		index++;
	}
	skip_spaces(cursor);
	if (**cursor != '\0')
		return (1);
	return (0);
}

static int	validate_target(char id, t_game *game)
{
	if (id == 'F' && game->map->floor_color != -1)
		return (1);
	if (id == 'C' && game->map->ceiling_color != -1)
		return (1);
	return (0);
}

int	parse_colors(char *line, t_game *game)
{
	char	*cursor;
	int		rgb[3];
	char	id;

	if (!line || !game)
		return (1);
	trim_line_end(line);
	cursor = line;
	while (*cursor && is_space(*cursor))
		cursor++;
	id = *cursor;
	if ((id != 'F' && id != 'C') || validate_target(id, game))
		return (1);
	cursor++;
	if (parse_rgb_values(&cursor, rgb))
		return (1);
	if (id == 'F')
		game->map->floor_color = rgb_to_int(rgb[0], rgb[1], rgb[2]);
	else
		game->map->ceiling_color = rgb_to_int(rgb[0], rgb[1], rgb[2]);
	return (0);
}
