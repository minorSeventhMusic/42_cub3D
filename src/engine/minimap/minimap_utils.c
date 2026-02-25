/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 13:15:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/11 17:15:41 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	minimap_choose_color(t_game *game, int map_x, int map_y)
{
	int	row_len;

	if (map_y < 0 || map_y >= game->map->height)
		return (minimap_floor_color_value(game));
	row_len = (int)ft_strlen(game->map->grid[map_y]);
	if (map_x < 0 || map_x >= row_len)
		return (minimap_floor_color_value(game));
	if (game->map->grid[map_y][map_x] == '1')
		return (game->map->minimap_wall_color);
	return (minimap_floor_color_value(game));
}

static void	minimap_plot_row(t_game *game, t_minimap_ctx *ctx,
		t_minimap_state *st, int sy)
{
	int	x;
	int	sx;

	x = 0;
	while (x < ctx->cell)
	{
		sx = st->screen_x + x;
		if (sx >= game->mm_x && sx < game->mm_x + game->mm_w && sx >= 0
			&& sx < WIDTH)
			put_pixel(&game->img, sx, sy, st->color);
		x++;
	}
}

static void	minimap_plot_cell(t_game *game, t_minimap_ctx *ctx,
		t_minimap_state *st)
{
	int	y;
	int	sy;

	y = 0;
	while (y < ctx->cell)
	{
		sy = st->screen_y + y;
		if (sy >= game->mm_y && sy < game->mm_y + game->mm_h && sy >= 0
			&& sy < HEIGHT)
			minimap_plot_row(game, ctx, st, sy);
		y++;
	}
}

void	minimap_draw_tiles(t_game *game, t_minimap_ctx *ctx)
{
	t_minimap_state	st;
	int				row_limit;
	int				col_limit;

	minimap_fill_background(game);
	row_limit = ctx->base_y + ctx->rows;
	col_limit = ctx->base_x + ctx->cols;
	st.map_y = ctx->base_y - 1;
	while (++st.map_y < row_limit)
	{
		st.screen_y = game->mm_y + (st.map_y - ctx->base_y) * ctx->cell
			- (int)ctx->offset_y;
		st.map_x = ctx->base_x - 1;
		while (++st.map_x < col_limit)
		{
			st.screen_x = game->mm_x + (st.map_x - ctx->base_x) * ctx->cell
				- (int)ctx->offset_x;
			st.color = minimap_choose_color(game, st.map_x, st.map_y);
			minimap_plot_cell(game, ctx, &st);
		}
	}
}

void	minimap_blit_point(t_game *game, t_ipoint pos)
{
	int	dy;
	int	dx;

	dy = -1;
	while (dy <= 1)
	{
		dx = -1;
		while (dx <= 1)
		{
			if (minimap_in_bounds(game, pos.x + dx, pos.y + dy))
				put_pixel(&game->img, pos.x + dx, pos.y + dy,
					MINIMAP_FOV_COLOR);
			dx++;
		}
		dy++;
	}
}
