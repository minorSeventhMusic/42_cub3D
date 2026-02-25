/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_rotation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 11:10:00 by codex             #+#    #+#             */
/*   Updated: 2025/11/06 13:05:38 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static float	mouse_rotation(t_mouse *m)
{
	float	md;

	md = m->accum_delta;
	if (md > 60.0f)
		md = 60.0f;
	else if (md < -60.0f)
		md = -60.0f;
	m->accum_delta = 0.0f;
	return (md * MOUSE_SENSITIVITY);
}

void	update_player_rotation(t_game *game)
{
	t_player	*player;
	float		key_rot;
	float		mouse_rot;

	player = &game->player;
	key_rot = 0.0f;
	if (player->right_rotate)
		key_rot -= ROT_SPEED;
	if (player->left_rotate)
		key_rot += ROT_SPEED;
	mouse_rot = mouse_rotation(&game->mouse);
	player->angle -= mouse_rot;
	player->angle += key_rot * game->delta_t * 60.0f;
	if (player->angle > 2 * PI)
		player->angle -= 2 * PI;
	if (player->angle < 0)
		player->angle += 2 * PI;
	player->dir.x = cos(player->angle);
	player->dir.y = -sin(player->angle);
}
