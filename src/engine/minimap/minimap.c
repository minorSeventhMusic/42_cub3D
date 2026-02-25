/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 13:20:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/11 17:15:51 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define MINIMAP_PLAYER_SIZE 2

static void	minimap_player_pixel(t_game *game, t_minimap_ctx *ctx,
		t_ipoint *player)
{
	t_fpoint	world;

	if (!player)
		return ;
	world.x = game->player.pos.x * BLOCK;
	world.y = game->player.pos.y * BLOCK;
	minimap_world_to_pixel(game, ctx, world, player);
}

static void	minimap_draw_player(t_game *game, t_ipoint player)
{
	int	dx;
	int	dy;

	dy = -MINIMAP_PLAYER_SIZE;
	while (dy <= MINIMAP_PLAYER_SIZE)
	{
		dx = -MINIMAP_PLAYER_SIZE;
		while (dx <= MINIMAP_PLAYER_SIZE)
		{
			if (minimap_in_bounds(game, player.x + dx, player.y + dy))
				put_pixel(&game->img, player.x + dx, player.y + dy, 0xFF0000);
			dx++;
		}
		dy++;
	}
}

void	minimap_draw(t_game *game)
{
	t_minimap_ctx	ctx;
	t_ipoint		player;

	if (!game->mm_show || game->map->height <= 0 || game->map->width <= 0)
	{
		return ;
	}
	minimap_update_dimensions(game);
	minimap_prepare(game, &ctx);
	minimap_draw_tiles(game, &ctx);
	minimap_player_pixel(game, &ctx, &player);
	minimap_draw_fov(game, &ctx, player);
	minimap_draw_player(game, player);
	minimap_draw_border(game);
}
