/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_mouse.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 17:10:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/24 15:54:57 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_mouse(t_mouse *mouse, int x, int y)
{
	mouse->last_x = x;
	mouse->last_y = y;
	mouse->initialized = true;
	mouse->accum_delta = 0.0f;
}

static int	handle_warp_state(t_game *game, int x, int y)
{
	(void)x;
	(void)y;
	if (game->mouse.warp_in_progress)
	{
		game->mouse.warp_in_progress = false;
		game->mouse.accum_delta = 0.0f;
		return (1);
	}
	if (!game->mouse.initialized)
	{
		init_mouse(&game->mouse, WIDTH / 2, HEIGHT / 2);
		game->mouse.needs_recenter = 1;
		return (1);
	}
	return (0);
}

void	recenter_mouse(t_game *game)
{
	int	center_x;
	int	center_y;

	center_x = WIDTH / 2;
	center_y = HEIGHT / 2;
	game->mouse.warp_in_progress = true;
	mlx_mouse_move(game->mlx, game->win, center_x, center_y);
}

int	mouse_move(int x, int y, t_game *game)
{
	int		center_x;
	float	delta;

	if (!game)
		return (0);
	if (handle_warp_state(game, x, y))
		return (0);
	center_x = WIDTH / 2;
	delta = (float)(x - center_x);
	game->mouse.accum_delta += delta;
	game->mouse.needs_recenter = true;
	return (0);
}
