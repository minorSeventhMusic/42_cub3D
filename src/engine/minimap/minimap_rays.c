/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_rays.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 14:55:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/11/06 13:08:37 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	mm_is_wall(float px, float py, t_game *game)
{
	int		mx;
	int		my;
	char	cell;
	t_door	*door;

	mx = (int)(px / (float)BLOCK);
	my = (int)(py / (float)BLOCK);
	if (mx < 0 || my < 0 || my >= game->map->height || mx >= game->map->width)
		return (1);
	cell = game->map->grid[my][mx];
	if (cell == '1')
		return (1);
	if (cell == '2')
	{
		door = find_door_at(game, vec_new(mx, my));
		if (!door || door->open < 0.9f)
			return (1);
	}
	return (0);
}

static float	minimap_hit_limit(t_game *game, float angle)
{
	float	dist;
	float	max_dist;
	float	step;
	float	buffer;

	dist = 0.0f;
	max_dist = MINIMAP_RAY_LEN * (float)BLOCK;
	step = (float)BLOCK / 8.0f;
	buffer = (float)BLOCK * 0.25f;
	while (dist <= max_dist)
	{
		if (mm_is_wall(game->player.pos.x * BLOCK + cosf(angle) * dist,
				game->player.pos.y * BLOCK - sinf(angle) * dist, game))
			return (fmaxf(0.0f, dist - buffer));
		dist += step;
	}
	return (max_dist);
}

static void	minimap_draw_ray_fill(t_game *game, t_minimap_ctx *ctx, float angle,
		float limit)
{
	float		dist;
	float		step;
	t_fpoint	world;
	t_ipoint	pos;

	step = (float)BLOCK / 12.0f;
	dist = 0.0f;
	while (dist <= limit)
	{
		world.x = game->player.pos.x * BLOCK + cosf(angle) * dist;
		world.y = game->player.pos.y * BLOCK - sinf(angle) * dist;
		if (mm_is_wall(world.x, world.y, game))
			break ;
		if (minimap_world_to_pixel(game, ctx, world, &pos))
			minimap_blit_point(game, pos);
		dist += step;
	}
}

static void	minimap_fill_sector(t_game *game, t_minimap_ctx *ctx,
		float base_angle, float half_fov)
{
	int		ray;
	float	current;
	float	step;
	float	limit;

	(void)base_angle;
	if (half_fov <= 0.0f)
		return ;
	step = (half_fov * 2.0f) / (float)(MINIMAP_RAY_COUNT - 1);
	ray = 0;
	while (ray < MINIMAP_RAY_COUNT)
	{
		current = game->player.angle - half_fov + step * (float)ray;
		limit = minimap_hit_limit(game, current);
		minimap_draw_ray_fill(game, ctx, current, limit);
		ray++;
	}
}

void	minimap_draw_fov(t_game *game, t_minimap_ctx *ctx, t_ipoint origin)
{
	float	half_fov;
	float	base;

	(void)origin;
	half_fov = FOV / 2.0f;
	base = atan2f(-game->player.dir.y, game->player.dir.x);
	minimap_fill_sector(game, ctx, base, half_fov);
}
