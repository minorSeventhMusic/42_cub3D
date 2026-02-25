/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 11:44:31 by cbotel            #+#    #+#             */
/*   Updated: 2025/11/06 12:38:38 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	p_is_blocked(float x, float y, t_map *map)
{
	return (is_blocked_cell(x, y, map));
}

static bool	p_is_walkable(float x, float y, t_map *map)
{
	int	cx;
	int	cy;

	cx = (int)x;
	cy = (int)y;
	if (cx >= 0 && cy >= 0 && cy < map->height && cx < map->width
		&& map->grid[cy][cx] == '2')
	{
		if (!is_blocked_cell(x, y, map))
			return (true);
	}
	if (p_is_blocked(x - PLAYER_RADIUS, y - PLAYER_RADIUS, map))
		return (false);
	if (p_is_blocked(x + PLAYER_RADIUS, y + PLAYER_RADIUS, map))
		return (false);
	if (p_is_blocked(x - PLAYER_RADIUS, y + PLAYER_RADIUS, map))
		return (false);
	if (p_is_blocked(x + PLAYER_RADIUS, y - PLAYER_RADIUS, map))
		return (false);
	return (true);
}

static void	p_try_move(t_player *p, float new_x, float new_y, t_map *map)
{
	bool	x_ok;
	bool	y_ok;

	if (p_is_walkable(new_x, new_y, map))
	{
		p->pos.x = new_x;
		p->pos.y = new_y;
		return ;
	}
	x_ok = p_is_walkable(new_x, p->pos.y, map);
	y_ok = p_is_walkable(p->pos.x, new_y, map);
	if (x_ok && !y_ok)
		p->pos.x = new_x;
	else if (!x_ok && y_ok)
		p->pos.y = new_y;
}

static void	p_move_dir(t_player *p, t_map *map, float dir_x, float dir_y)
{
	float	new_x;
	float	new_y;
	float	adj_speed;

	if (p->allow_slide)
		adj_speed = MOVE_SPEED * 0.75f;
	else
		adj_speed = MOVE_SPEED;
	new_x = p->pos.x + dir_x * adj_speed;
	new_y = p->pos.y + dir_y * adj_speed;
	p_try_move(p, new_x, new_y, map);
}

void	move_player(t_game *game)
{
	t_vec		left;
	t_player	*player;
	float		speed_scale;

	player = &game->player;
	update_player_rotation(game);
	speed_scale = game->delta_t * 60.0f;
	left.x = sin(player->angle);
	left.y = cos(player->angle);
	player->allow_slide = (player->key_up || player->key_down)
		&& (player->key_left || player->key_right);
	if (player->key_up)
		p_move_dir(player, game->map,
			player->dir.x * speed_scale, player->dir.y * speed_scale);
	if (player->key_down)
		p_move_dir(player, game->map,
			-player->dir.x * speed_scale, -player->dir.y * speed_scale);
	if (player->key_right)
		p_move_dir(player, game->map,
			left.x * speed_scale, left.y * speed_scale);
	if (player->key_left)
		p_move_dir(player, game->map,
			-left.x * speed_scale, -left.y * speed_scale);
}
