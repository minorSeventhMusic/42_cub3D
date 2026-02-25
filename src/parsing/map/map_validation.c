/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/03 18:35:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/24 12:10:20 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_valid_map_char(char c)
{
	return (c == '0' || c == '1' || c == '2' || c == 'N'
		|| c == 'S' || c == 'E' || c == 'W' || c == ' ');
}

static int	get_max_width(t_game *game)
{
	int	row;
	int	width;
	int	current;

	row = 0;
	width = 0;
	while (game->map->grid[row])
	{
		current = ft_strlen(game->map->grid[row]);
		if (current > width)
			width = current;
		row++;
	}
	return (width);
}

int			map_get_cell(t_game *game, int y, int x);
int			map_cell_invalid(t_game *game, int row, int col);

static int	check_enclosed(t_game *game)
{
	int	row;
	int	col;

	row = 0;
	game->map->width = get_max_width(game);
	while (game->map->grid[row])
	{
		col = 0;
		while (game->map->grid[row][col])
		{
			if (map_cell_invalid(game, row, col))
				return (1);
			col++;
		}
		row++;
	}
	return (0);
}

int	validate_map(t_game *game)
{
	if (!game->map->grid || game->map->height < 3)
		parse_error_exit(game, "Map is too small");
	if (!game->map->no_texture || !game->map->so_texture
		|| !game->map->we_texture || !game->map->ea_texture)
		parse_error_exit(game, "Missing texture definitions");
	if (game->map->floor_color == -1 || game->map->ceiling_color == -1)
		parse_error_exit(game, "Missing color definitions (F and C required)");
	if (find_player(game))
		parse_error_exit(game, "Map must have one player (N, S, E, or W)");
	if (check_enclosed(game))
		parse_error_exit(game, "Map has holes or open edges");
	return (0);
}
