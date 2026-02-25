/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 15:46:45 by cbotel            #+#    #+#             */
/*   Updated: 2025/11/06 13:00:47 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* returns true when ray hits (stop), false to continue stepping */
static bool	cell_blocks(t_game *game, t_map *map)
{
	int		x;
	int		y;
	char	c;

	x = (int)game->player.grid.x;
	y = (int)game->player.grid.y;
	if (x < 0 || y < 0 || y >= map->height || x >= map->width)
		return (true);
	c = map->grid[y][x];
	if (c == '1')
		return (true);
	if (c == '2')
		return (dda_handle_door(game));
	return (false);
}

static void	calc_wall_dir(t_player *player)
{
	if (player->side == 0)
	{
		if (player->step.x > 0)
			player->wall_dir = EAST;
		else
			player->wall_dir = WEST;
	}
	else
	{
		if (player->step.y > 0)
			player->wall_dir = SOUTH;
		else
			player->wall_dir = NORTH;
	}
}

float	calc_ray_dist(t_player *p)
{
	float	dist;

	if (p->side == 0)
		dist = (p->grid.x - p->pos.x + (1 - p->step.x) / 2.0f) / p->ray_dir.x;
	else
		dist = (p->grid.y - p->pos.y + (1 - p->step.y) / 2.0f) / p->ray_dir.y;
	if (dist < 0.001f)
		dist = 0.001f;
	return (dist);
}

void	run_dda(t_game *game, t_player *player, t_map *map)
{
	bool	hit;

	hit = false;
	while (!hit)
	{
		if (player->grid_dist.x < player->grid_dist.y)
		{
			player->grid_dist.x += player->delta_dist.x;
			player->grid.x += player->step.x;
			player->side = 0;
		}
		else
		{
			player->grid_dist.y += player->delta_dist.y;
			player->grid.y += player->step.y;
			player->side = 1;
		}
		hit = cell_blocks(game, map);
	}
	calc_wall_dir(player);
	player->perp_dist = calc_ray_dist(player);
}
