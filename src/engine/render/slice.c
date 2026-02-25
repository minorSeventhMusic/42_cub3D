/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   slice.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:39:20 by cbotel            #+#    #+#             */
/*   Updated: 2025/10/11 17:19:12 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static float	calc_wall_hit_pos(t_game *g)
{
	float	wall_x;

	if (g->player.side == 0)
		wall_x = g->player.pos.y + g->player.perp_dist * g->player.ray_dir.y;
	else
		wall_x = g->player.pos.x + g->player.perp_dist * g->player.ray_dir.x;
	wall_x -= floorf(wall_x);
	return (wall_x);
}

static void	find_tex_by_wall_dir(t_game *g, t_slice *s)
{
	if (g->player.door && g->map->door_tex.img)
	{
		s->tex = &g->map->door_tex;
		return ;
	}
	if (g->player.wall_dir == NORTH)
		s->tex = &g->map->no_tex;
	else if (g->player.wall_dir == SOUTH)
		s->tex = &g->map->so_tex;
	else if (g->player.wall_dir == EAST)
		s->tex = &g->map->ea_tex;
	else
		s->tex = &g->map->we_tex;
}

/* compute texture x coordinate and prepare vertical texture stepping */
static void	compute_textures(t_game *g, t_slice *s, float *wx, float *lh)
{
	s->tex_x = (int)(*wx * (float)s->tex->width);
	if (s->tex_x < 0)
		s->tex_x = 0;
	else if (s->tex_x >= s->tex->width)
		s->tex_x = s->tex->width - 1;
	if ((g->player.side == 0 && g->player.ray_dir.x > 0) || (g->player.side == 1
			&& g->player.ray_dir.y < 0))
		s->tex_x = s->tex->width - s->tex_x - 1;
	s->step = (float)s->tex->height / *lh;
	s->tex_pos = (s->start - HEIGHT / 2 + *lh / 2) * s->step;
}

t_slice	make_slice(t_game *game)
{
	t_slice	slice;
	float	line_h;
	float	wall_x;

	line_h = (float)HEIGHT / game->player.perp_dist;
	slice.start = (int)(-line_h / 2 + HEIGHT / 2);
	if (slice.start < 0)
		slice.start = 0;
	slice.end = (int)(line_h / 2 + HEIGHT / 2);
	if (slice.end >= HEIGHT)
		slice.end = HEIGHT - 1;
	wall_x = calc_wall_hit_pos(game);
	find_tex_by_wall_dir(game, &slice);
	compute_textures(game, &slice, &wall_x, &line_h);
	slice.ceil_color = game->map->ceiling_color;
	slice.floor_color = game->map->floor_color;
	return (slice);
}
