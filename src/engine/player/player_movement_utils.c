/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 15:20:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/23 15:20:00 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	door_orientation(t_map *map, int cx, int cy)
{
	bool	up;
	bool	down;
	bool	left;
	bool	right;

	up = (cy - 1 < 0) || (cx < 0) || (cx >= (int)ft_strlen(map->grid[cy - 1]))
		|| (map->grid[cy - 1][cx] == '1');
	down = (cy + 1 >= map->height) || (cx < 0)
		|| (cx >= (int)ft_strlen(map->grid[cy + 1]))
		|| (map->grid[cy + 1][cx] == '1');
	left = (cx - 1 < 0) || (cy < 0) || (cy >= map->height)
		|| (cx - 1 >= (int)ft_strlen(map->grid[cy]))
		|| (map->grid[cy][cx - 1] == '1');
	right = (cx + 1 >= (int)ft_strlen(map->grid[cy])) || (cy < 0)
		|| (cy >= map->height)
		|| (map->grid[cy][cx + 1] == '1');
	if ((up || down) && !(left || right))
		return (1);
	if ((left || right) && !(up || down))
		return (2);
	return (0);
}

static bool	door_slice_open(t_door *door, float fx, float fy, int orient)
{
	float	open;

	open = door->open;
	if (open <= 0.0f)
		return (false);
	if (door->open >= 0.90f)
		return (true);
	if (orient == 1)
		return (fx < open + 0.05f);
	if (orient == 2)
		return (fy < open + 0.05f);
	return (fx < open + 0.05f || fy < open + 0.05f);
}

static int	door_blocked(float x, float y, t_map *map, t_ipoint grid)
{
	t_door	*door;
	float	fx;
	float	fy;

	door = find_door_at(map->game_ref, vec_new(grid.x, grid.y));
	if (!door)
		return (1);
	if ((int)map->game_ref->player.pos.x == grid.x
		&& (int)map->game_ref->player.pos.y == grid.y)
		return (0);
	fy = y - (float)grid.y;
	fx = x - (float)grid.x;
	if (door_slice_open(door, fx, fy,
			door_orientation(map, grid.x, grid.y)))
		return (0);
	return (1);
}

int	is_blocked_cell(float x, float y, t_map *map)
{
	int		cx;
	int		cy;
	char	c;

	cx = (int)x;
	cy = (int)y;
	if (cx < 0 || cy < 0 || cy >= map->height || cx >= map->width)
		return (1);
	c = map->grid[cy][cx];
	if (c == '1')
		return (1);
	if (c != '2')
		return (0);
	return (door_blocked(x, y, map, (t_ipoint){cx, cy}));
}
