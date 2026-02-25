/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   column.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:14:35 by cbotel            #+#    #+#             */
/*   Updated: 2025/10/24 15:42:49 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	apply_dist_shading(t_game *game, int color, float dist)
{
	float	shade;
	int		r;
	int		g;
	int		b;

	shade = 1.0f / (1.0f + SHADE * dist);
	if (shade > 1.0f)
		shade = 1.0f;
	if (shade < 0.2f)
		shade = MIN_SHADE;
	if (game->player.side == 1)
		shade *= SIDE_SHADE;
	r = (int)(((color >> 16) & 0xFF) * shade);
	g = (int)(((color >> 8) & 0xFF) * shade);
	b = (int)((color & 0xFF) * shade);
	return ((r << 16) | (g << 8) | b);
}

static int	get_tex_color(t_slice *s, t_game *g)
{
	int	tex_y;
	int	color;

	tex_y = (int)s->tex_pos & (s->tex->height - 1);
	s->tex_pos += s->step;
	color = s->tex->data[s->tex->width * tex_y + s->tex_x];
	return (apply_dist_shading(g, color, g->player.perp_dist));
}

static int	get_fallback_color(t_game *g)
{
	int	color;

	if (g->player.door)
		color = FB_DOOR;
	else if (g->player.side == 0)
		color = FB_VERT_WALL;
	else
		color = FB_HOR_WALL;
	return (apply_dist_shading(g, color, g->player.perp_dist));
}

static int	apply_row_fog(t_game *g, int color, int y)
{
	float	mid;
	float	shade;
	int		rgb[3];

	(void)g;
	mid = fabsf((float)y - (float)HEIGHT * 0.5f) / ((float)HEIGHT * 0.5f);
	if (mid < 0.0001f)
		mid = 0.0001f;
	shade = 1.0f / (1.0f + SHADE * (1.0f / mid));
	if (shade > 1.0f)
		shade = 1.0f;
	else if (shade < MIN_SHADE)
		shade = MIN_SHADE;
	rgb[0] = (int)(((color >> 16) & 0xFF) * shade);
	rgb[1] = (int)(((color >> 8) & 0xFF) * shade);
	rgb[2] = (int)((color & 0xFF) * shade);
	return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}

void	fill_column(t_game *game, int x, t_slice slice)
{
	int	y;
	int	color;

	y = 0;
	while (y < HEIGHT)
	{
		if (y < slice.start)
			color = apply_row_fog(game, slice.ceil_color, y);
		else if (y <= slice.end)
		{
			if (slice.tex && slice.tex->data)
				color = get_tex_color(&slice, game);
			else
				color = get_fallback_color(game);
		}
		else
			color = apply_row_fog(game, slice.floor_color, y);
		put_pixel(&game->img, x, y, color);
		y++;
	}
}
