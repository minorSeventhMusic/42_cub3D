/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 17:10:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/23 14:52:07 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	player_wrap_angle(t_player *player)
{
	player->angle = fmodf(player->angle, 2.0f * PI);
	if (player->angle < 0.0f)
		player->angle += 2.0f * PI;
}

static int	space_pressed_edge(t_game *g, bool *pressed)
{
	if (g->player.key_space && !*pressed)
	{
		*pressed = true;
		return (1);
	}
	if (!g->player.key_space)
		*pressed = false;
	return (0);
}

static int	player_on_door_cell(t_game *g, t_door *d)
{
	int	px;
	int	py;

	px = (int)g->player.pos.x;
	py = (int)g->player.pos.y;
	return (px == (int)d->pos.x && py == (int)d->pos.y);
}

static void	apply_door_toggle(t_door *d)
{
	d->opening = !d->opening;
	if (d->opening && d->open <= 0.0f)
		d->open = 0.01f;
	else if (!d->opening && d->open >= 1.0f)
		d->open = 0.99f;
	if (d->opening)
		d->auto_close_timer = DOOR_CLOSE_TIME;
}

void	check_door_interaction(t_game *game)
{
	static bool	pressed = false;
	t_door		*door;

	if (!space_pressed_edge(game, &pressed))
		return ;
	door = find_door_in_front(game);
	if (!door || door->locked)
		return ;
	if (door->opening && player_on_door_cell(game, door))
		return ;
	apply_door_toggle(door);
}
