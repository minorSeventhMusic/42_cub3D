/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_free.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 13:34:13 by cbotel            #+#    #+#             */
/*   Updated: 2025/10/23 15:17:20 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	mouse_destroy(t_game *game)
{
	exit_game(game);
	return (0);
}

void	destroy_images(t_game *game)
{
	if (!game || !game->mlx)
		return ;
	if (game->img.ptr)
	{
		mlx_destroy_image(game->mlx, game->img.ptr);
		game->img.ptr = NULL;
		game->img.data = NULL;
	}
	if (game->map)
	{
		if (game->map->no_tex.img)
			mlx_destroy_image(game->mlx, game->map->no_tex.img);
		if (game->map->so_tex.img)
			mlx_destroy_image(game->mlx, game->map->so_tex.img);
		if (game->map->ea_tex.img)
			mlx_destroy_image(game->mlx, game->map->ea_tex.img);
		if (game->map->we_tex.img)
			mlx_destroy_image(game->mlx, game->map->we_tex.img);
		if (game->map->door_tex.img)
			mlx_destroy_image(game->mlx, game->map->door_tex.img);
	}
}

static void	free_doors(t_game *game)
{
	if (game->doors)
	{
		free(game->doors);
		game->doors = NULL;
		game->door_count = 0;
	}
}

static void	destroy_window_and_mlx(t_game *game)
{
	if (game->win)
	{
		mlx_destroy_window(game->mlx, game->win);
		game->win = NULL;
	}
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
}

int	exit_game(t_game *game)
{
	if (!game)
		exit(0);
	if (game->mlx && game->win)
		mlx_mouse_show(game->mlx, game->win);
	destroy_images(game);
	free_doors(game);
	if (game->map)
	{
		free_map(game->map);
		game->map = NULL;
	}
	destroy_window_and_mlx(game);
	exit(0);
}
