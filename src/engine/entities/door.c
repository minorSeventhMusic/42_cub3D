/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:17:39 by cbotel            #+#    #+#             */
/*   Updated: 2025/10/24 16:00:18 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_door	*find_door_at(t_game *game, t_vec grid)
{
	int	i;

	i = 0;
	while (i < game->door_count)
	{
		if ((int)game->doors[i].pos.x == grid.x
			&& (int)game->doors[i].pos.y == grid.y)
			return (&game->doors[i]);
		i++;
	}
	return (NULL);
}

static bool	dda_hits_door(t_player *p, t_door *door)
{
	float	ray_hit_pos;
	float	open_edge;

	if (p->side == 0)
	{
		ray_hit_pos = p->pos.y + p->perp_dist * p->ray_dir.y;
		ray_hit_pos = fmodf(ray_hit_pos, BLOCK);
	}
	else
	{
		ray_hit_pos = p->pos.x + p->perp_dist * p->ray_dir.x;
		ray_hit_pos = fmodf(ray_hit_pos, BLOCK);
	}
	if (ray_hit_pos < 0)
		ray_hit_pos += BLOCK;
	open_edge = door->open * BLOCK;
	if (ray_hit_pos >= open_edge)
		return (true);
	return (false);
}

bool	dda_handle_door(t_game *g)
{
	t_door	*door;

	door = find_door_at(g, g->player.grid);
	if (!door)
		return (false);
	if (door->open >= 1.0f)
		return (false);
	if (door->open <= 0.0f)
	{
		g->player.door = true;
		return (true);
	}
	if (dda_hits_door(&g->player, door))
	{
		g->player.door = true;
		return (true);
	}
	return (false);
}
