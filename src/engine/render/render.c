/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 15:37:54 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/24 15:40:22 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	render_column(t_game *game, float angle, int screen_x)
{
	t_player	*player;
	t_slice		slice;

	(void)angle;
	player = &game->player;
	init_dda_from_plane(player, screen_x);
	run_dda(game, player, game->map);
	player->perp_dist = calc_ray_dist(player);
	slice = make_slice(game);
	fill_column(game, screen_x, slice);
	player->door = false;
}
