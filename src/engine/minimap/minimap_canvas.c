/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_canvas.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 15:25:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/24 16:00:53 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	minimap_fill_background(t_game *game)
{
	int	y;
	int	x;
	int	color;

	if (!game)
		return ;
	color = minimap_floor_color_value(game);
	y = 0;
	while (y < game->mm_h)
	{
		x = 0;
		while (x < game->mm_w)
		{
			put_pixel(&game->img, game->mm_x + x, game->mm_y + y, color);
			x++;
		}
		y++;
	}
}

static void	minimap_edge_horizontal(t_game *game, int offset)
{
	int	x;
	int	top;
	int	bottom;

	top = game->mm_y + offset;
	bottom = game->mm_y + game->mm_h - 1 - offset;
	if (top < game->mm_y || top >= game->mm_y + game->mm_h)
		return ;
	x = 0;
	while (x < game->mm_w)
	{
		put_pixel(&game->img, game->mm_x + x, top, MINIMAP_BORDER_COLOR);
		if (bottom != top)
			put_pixel(&game->img, game->mm_x + x, bottom, MINIMAP_BORDER_COLOR);
		x++;
	}
}

static void	minimap_edge_vertical(t_game *game, int offset)
{
	int	y;
	int	left;
	int	right;

	left = game->mm_x + offset;
	right = game->mm_x + game->mm_w - 1 - offset;
	if (left < game->mm_x || left >= game->mm_x + game->mm_w)
		return ;
	y = 0;
	while (y < game->mm_h)
	{
		put_pixel(&game->img, left, game->mm_y + y, MINIMAP_BORDER_COLOR);
		if (right != left)
			put_pixel(&game->img, right, game->mm_y + y, MINIMAP_BORDER_COLOR);
		y++;
	}
}

void	minimap_draw_border(t_game *game)
{
	int	offset;

	if (!game)
		return ;
	offset = 0;
	while (offset < MINIMAP_BORDER_SIZE)
	{
		minimap_edge_horizontal(game, offset);
		minimap_edge_vertical(game, offset);
		offset++;
	}
}
