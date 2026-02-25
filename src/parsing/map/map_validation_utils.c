/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 18:28:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/11 18:28:00 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	map_get_cell(t_game *game, int y, int x)
{
	int	len;

	if (y < 0 || x < 0 || y >= game->map->height)
		return (' ');
	len = ft_strlen(game->map->grid[y]);
	if (x >= len)
		return (' ');
	return (game->map->grid[y][x]);
}

int	map_cell_invalid(t_game *game, int row, int col)
{
	char	c;

	c = game->map->grid[row][col];
	if (!is_valid_map_char(c))
		return (1);
	if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
	{
		if (row == 0 || col == 0
			|| row == game->map->height - 1
			|| col == game->map->width - 1)
			return (1);
		if (map_get_cell(game, row - 1, col) == ' '
			|| map_get_cell(game, row + 1, col) == ' '
			|| map_get_cell(game, row, col - 1) == ' '
			|| map_get_cell(game, row, col + 1) == ' ')
			return (1);
	}
	return (0);
}
