/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_update.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 11:20:00 by codex             #+#    #+#             */
/*   Updated: 2025/10/24 11:20:00 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	update_door_state(t_door *door, float capped_dt)
{
	if (door->opening && door->open < 1.0f)
		door->open += capped_dt * DOOR_SPEED;
	else if (!door->opening && door->open > 0.0f)
		door->open -= capped_dt * DOOR_SPEED;
	if (door->open < 0.0f)
		door->open = 0.0f;
	if (door->open > 1.0f)
		door->open = 1.0f;
}

static void	process_auto_close(t_game *game, int i, float capped_dt)
{
	int	px;
	int	py;

	px = (int)game->player.pos.x;
	py = (int)game->player.pos.y;
	if (!(px == (int)game->doors[i].pos.x && py == (int)game->doors[i].pos.y))
	{
		game->doors[i].auto_close_timer -= capped_dt;
		if (game->doors[i].auto_close_timer <= 0.0f)
			game->doors[i].opening = false;
	}
	else if (game->doors[i].auto_close_timer < DOOR_CLOSE_TIME)
		game->doors[i].auto_close_timer = DOOR_CLOSE_TIME;
}

void	update_doors(t_game *game, float delta_t)
{
	int		i;
	float	capped_dt;

	capped_dt = delta_t;
	if (capped_dt > 0.1f)
		capped_dt = 0.1f;
	i = 0;
	while (i < game->door_count)
	{
		if (game->doors[i].open >= 1.0f
			&& game->doors[i].auto_close_timer > 0.0f)
			process_auto_close(game, i, capped_dt);
		update_door_state(&game->doors[i], capped_dt);
		i++;
	}
}
