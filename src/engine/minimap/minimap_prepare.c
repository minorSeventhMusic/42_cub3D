/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_prepare.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 13:45:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/11 17:15:21 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	minimap_set_dimensions(t_game *game, t_minimap_ctx *ctx)
{
	float	visible_cols;
	float	visible_rows;

	ctx->cell = MINIMAP_CELL_SIZE;
	ctx->rows = (game->mm_h + ctx->cell - 1) / ctx->cell;
	ctx->cols = (game->mm_w + ctx->cell - 1) / ctx->cell;
	if (game->map->height > ctx->rows)
	{
		ctx->rows += 2;
	}
	if (game->map->width > ctx->cols)
	{
		ctx->cols += 2;
	}
	visible_cols = game->mm_w / (float)ctx->cell;
	visible_rows = game->mm_h / (float)ctx->cell;
	ctx->start_x = game->player.pos.x - visible_cols / 2.0f;
	ctx->start_y = game->player.pos.y - visible_rows / 2.0f;
}

static void	minimap_clamp_position(t_game *game, t_minimap_ctx *ctx)
{
	float	max_x;
	float	max_y;
	float	visible_cols;
	float	visible_rows;

	visible_cols = game->mm_w / (float)ctx->cell;
	visible_rows = game->mm_h / (float)ctx->cell;
	max_x = (float)game->map->width - visible_cols;
	max_y = (float)game->map->height - visible_rows;
	if (max_x < 0.0f)
		max_x = 0.0f;
	if (max_y < 0.0f)
		max_y = 0.0f;
	ctx->start_x = fmaxf(0.0f, fminf(ctx->start_x, max_x));
	ctx->start_y = fmaxf(0.0f, fminf(ctx->start_y, max_y));
	ctx->base_x = (int)floorf(ctx->start_x);
	ctx->base_y = (int)floorf(ctx->start_y);
	ctx->offset_x = (ctx->start_x - (float)ctx->base_x) * ctx->cell;
	ctx->offset_y = (ctx->start_y - (float)ctx->base_y) * ctx->cell;
}

void	minimap_prepare(t_game *game, t_minimap_ctx *ctx)
{
	minimap_set_dimensions(game, ctx);
	minimap_clamp_position(game, ctx);
}
