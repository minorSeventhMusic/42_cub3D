/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 15:23:57 by cbotel            #+#    #+#             */
/*   Updated: 2025/11/06 13:09:12 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* ensure one toggle per press (ignore auto-repeat) */
static bool	g_m_down = false;

static void	key_set_move(int keysym, t_game *game, bool v)
{
	if (keysym == XK_w || keysym == XK_W)
		game->player.key_up = v;
	if (keysym == XK_s)
		game->player.key_down = v;
	if (keysym == XK_a)
		game->player.key_left = v;
	if (keysym == XK_d)
		game->player.key_right = v;
	if (keysym == XK_Left)
		game->player.left_rotate = v;
	if (keysym == XK_Right)
		game->player.right_rotate = v;
	if (keysym == XK_space)
		game->player.key_space = v;
}

int	key_press(int keysym, t_game *game)
{
	if (!game)
		return (1);
	if (keysym == XK_Escape)
		exit_game(game);
	if (keysym == XK_m || keysym == XK_M)
	{
		if (!g_m_down)
		{
			game->mm_show = !game->mm_show;
			g_m_down = true;
		}
		return (0);
	}
	key_set_move(keysym, game, true);
	return (0);
}

int	key_release(int keysym, t_game *game)
{
	if (!game)
		return (1);
	if (keysym == XK_m || keysym == XK_M)
	{
		g_m_down = false;
		return (0);
	}
	key_set_move(keysym, game, false);
	return (0);
}

void	init_player(t_player *player)
{
	ft_bzero(player, sizeof(t_player));
	player->pos.x = 3.5f;
	player->pos.y = 3.5f;
	player->grid.x = (int)player->pos.x;
	player->grid.y = (int)player->pos.y;
	player->angle = PI / 2.0f;
}
