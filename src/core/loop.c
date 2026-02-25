/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 18:05:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/24 15:10:22 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	render_frame(t_game *game)
{
	int			x;

	clear_image(&game->img);
	x = 0;
	while (x < WIDTH)
	{
		render_column(game, 0.0f, x);
		x++;
	}
	if (BONUS_ENABLED)
	{
		if (game->mm_show)
		{
			minimap_fill_background(game);
			minimap_draw(game);
		}
	}
}

static void	present_and_cap(t_game *game, struct timeval start_tv)
{
	struct timeval	end_tv;
	long long		target_ms;
	long long		frame_ms;

	mlx_put_image_to_window(game->mlx, game->win, game->img.ptr, 0, 0);
	if (game->target_fps <= 0)
		game->target_fps = 60;
	target_ms = 1000LL / (long long)game->target_fps;
	while (1)
	{
		gettimeofday(&end_tv, NULL);
		frame_ms = (end_tv.tv_sec - start_tv.tv_sec) * 1000LL
			+ (end_tv.tv_usec - start_tv.tv_usec) / 1000LL;
		if (frame_ms >= target_ms)
			break ;
		if (BONUS_ENABLED)
		{
			if ((target_ms - frame_ms) > 2)
				usleep((useconds_t)1000);
		}
	}
}

int	draw_loop(t_game *game)
{
	struct timeval	start_tv;

	gettimeofday(&start_tv, NULL);
	game->delta_t = get_delta_time();
	update_player_rotation(game);
	if (BONUS_ENABLED)
	{
		check_door_interaction(game);
		update_doors(game, game->delta_t);
	}
	move_player(game);
	update_camera(&game->player);
	render_frame(game);
	present_and_cap(game, start_tv);
	if (game->mouse.needs_recenter)
	{
		recenter_mouse(game);
		game->mouse.needs_recenter = false;
	}
	return (0);
}
