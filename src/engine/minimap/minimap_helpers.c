/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:05:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/11 17:14:54 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	minimap_in_bounds(t_game *game, int x, int y)
{
	if (!game)
		return (0);
	if (x < game->mm_x || y < game->mm_y)
		return (0);
	if (x >= game->mm_x + game->mm_w)
		return (0);
	if (y >= game->mm_y + game->mm_h)
		return (0);
	return (1);
}

int	minimap_world_to_pixel(t_game *game, t_minimap_ctx *ctx, t_fpoint world,
		t_ipoint *out)
{
	float	map_x;
	float	map_y;

	if (!out || !game || !ctx)
		return (0);
	map_x = world.x / (float)BLOCK - ctx->start_x;
	map_y = world.y / (float)BLOCK - ctx->start_y;
	out->x = game->mm_x + (int)(map_x * ctx->cell);
	out->y = game->mm_y + (int)(map_y * ctx->cell);
	return (minimap_in_bounds(game, out->x, out->y));
}

int	minimap_floor_color_value(t_game *game)
{
	if (!game)
		return (DEFAULT_MINIMAP_FLOOR_COLOR);
	if (game->map->floor_color >= 0)
		return (game->map->floor_color & 0x00FFFFFF);
	return (DEFAULT_MINIMAP_FLOOR_COLOR);
}
