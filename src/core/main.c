/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 11:12:06 by cbotel            #+#    #+#             */
/*   Updated: 2025/10/24 16:09:47 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	init_graphics(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (exit_game(game));
	init_textures(game);
	if (BONUS_ENABLED)
	{
		minimap_init(game);
		update_minimap_wall_color(game);
	}
	game->win = mlx_new_window(game->mlx, WIDTH, HEIGHT, "Game");
	if (!game->win)
		return (exit_game(game));
	game->img = init_img(game->mlx);
	if (!game->img.ptr || !game->img.data)
		return (exit_game(game));
	if (BONUS_ENABLED)
		mlx_mouse_hide(game->mlx, game->win);
	if (game->target_fps <= 0)
		game->target_fps = 60;
	return (0);
}

int	init_game(t_game *game)
{
	if (game->player.pos.x == 0.0f && game->player.pos.y == 0.0f)
		init_player(&game->player);
	if (!game->map)
		return (1);
	game->map->game_ref = game;
	init_doors(game);
	if (init_graphics(game))
		return (1);
	return (0);
}

/* draw_loop and frame helpers moved to core/loop.c */

static int	parse_and_init(t_game *game, int argc, char **argv)
{
	if (argc != 2)
	{
		printf("Usage: ./cub3d <map.cub>\n");
		return (1);
	}
	game->map = malloc(sizeof(t_map));
	if (!game->map)
		return (1);
	ft_bzero(game->map, sizeof(t_map));
	game->map->floor_color = -1;
	game->map->ceiling_color = -1;
	if (parse_file(argv[1], game) || validate_map(game))
		return (1);
	if (init_game(game))
	{
		printf("Error: initialization failed.\n");
		return (1);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(t_game));
	if (parse_and_init(&game, argc, argv))
		return (1);
	mlx_hook(game.win, 17, 0, mouse_destroy, &game);
	mlx_hook(game.win, 2, 1L << 0, key_press, &game);
	mlx_hook(game.win, 3, 1L << 1, key_release, &game);
	if (BONUS_ENABLED)
		mlx_hook(game.win, MotionNotify, PointerMotionMask, mouse_move, &game);
	mlx_loop_hook(game.mlx, draw_loop, &game);
	mlx_loop(game.mlx);
	exit_game(&game);
	return (0);
}
