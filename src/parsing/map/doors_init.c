/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   doors_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 12:12:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/23 15:33:24 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	count_doors(t_map *map)
{
	int	row;
	int	col;
	int	count;

	count = 0;
	row = 0;
	while (row < map->height && map->grid[row])
	{
		col = 0;
		while (map->grid[row][col])
		{
			if (map->grid[row][col] == '2')
				count++;
			col++;
		}
		row++;
	}
	return (count);
}

static void	fill_doors_array(t_door *doors, t_map *map)
{
	int	row;
	int	col;
	int	idx;

	idx = 0;
	row = 0;
	while (row < map->height && map->grid[row])
	{
		col = 0;
		while (map->grid[row][col])
		{
			if (map->grid[row][col] == '2')
			{
				doors[idx].pos = vec_new(col, row);
				doors[idx].open = 0.0f;
				doors[idx].locked = false;
				doors[idx].opening = false;
				doors[idx].auto_close_timer = 0.0f;
				idx++;
			}
			col++;
		}
		row++;
	}
}

void	init_doors(t_game *game)
{
	int	count;

	game->doors = NULL;
	game->door_count = 0;
	if (!game || !game->map || !game->map->grid)
		return ;
	count = count_doors(game->map);
	if (count <= 0)
		return ;
	game->doors = malloc(sizeof(t_door) * count);
	if (!game->doors)
		return ;
	game->door_count = count;
	fill_doors_array(game->doors, game->map);
}
