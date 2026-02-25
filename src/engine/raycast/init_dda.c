/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_dda.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:20:46 by cbotel            #+#    #+#             */
/*   Updated: 2025/10/11 17:18:19 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*	calculate delta distance: step size for 1 grid crossing,
	use INFINITY (math.h) to prevent division by 0
	"how far along the ray do I need to travel to cross one grid line" */
static void	calc_delta_dist(t_player *p)
{
	if (p->ray_dir.x == 0)
		p->delta_dist.x = INFINITY;
	else
		p->delta_dist.x = fabs(1.0f / p->ray_dir.x);
	if (p->ray_dir.y == 0)
		p->delta_dist.y = INFINITY;
	else
		p->delta_dist.y = fabs(1.0f / p->ray_dir.y);
}

/*	find step direction and initial side distances
	"which way am I stepping and how far to the first grid boundary" */
static void	calc_dir_dist(t_player *p)
{
	if (p->ray_dir.x < 0)
	{
		p->step.x = -1;
		p->grid_dist.x = (p->pos.x - p->grid.x) * p->delta_dist.x;
	}
	else
	{
		p->step.x = 1;
		p->grid_dist.x = (p->grid.x + 1.0 - p->pos.x) * p->delta_dist.x;
	}
	if (p->ray_dir.y < 0)
	{
		p->step.y = -1;
		p->grid_dist.y = (p->pos.y - p->grid.y) * p->delta_dist.y;
	}
	else
	{
		p->step.y = 1;
		p->grid_dist.y = (p->grid.y + 1.0 - p->pos.y) * p->delta_dist.y;
	}
}

/*	initialize raycasting values for one ray */
void	init_dda(t_player *p, float angle)
{
	p->ray_angle = angle;
	p->ray_dir = vec_new(cos(angle), -sin(angle));
	p->grid = vec_new((int)(p->pos.x), (int)(p->pos.y));
	calc_delta_dist(p);
	calc_dir_dist(p);
}

void	init_dda_from_plane(t_player *p, int screen_x)
{
	float	camx;

	camx = 2.0f * ((float)screen_x / (float)WIDTH) - 1.0f;
	p->ray_dir.x = p->dir.x + p->plane.x * camx;
	p->ray_dir.y = p->dir.y + p->plane.y * camx;
	p->grid.x = (int)p->pos.x;
	p->grid.y = (int)p->pos.y;
	calc_delta_dist(p);
	calc_dir_dist(p);
}

/* Computes direction and camera plane based on current player angle */
void	update_camera(t_player *player)
{
	float	hfov;
	float	tan_hfov;

	hfov = FOV * 0.5f;
	tan_hfov = tanf(hfov);
	player->dir.x = cos(player->angle);
	player->dir.y = -sin(player->angle);
	player->plane.x = -player->dir.y * tan_hfov;
	player->plane.y = player->dir.x * tan_hfov;
}
