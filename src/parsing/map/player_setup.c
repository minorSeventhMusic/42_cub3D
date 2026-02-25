/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_setup.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 16:40:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/11/06 12:56:30 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static void	set_player_angle(t_game *game, char orientation)
{
	if (orientation == 'N')
		game->player.angle = PI / 2;
	else if (orientation == 'S')
		game->player.angle = 3 * PI / 2;
	else if (orientation == 'E')
		game->player.angle = 0;
	else if (orientation == 'W')
		game->player.angle = PI;
}

static void	set_player_position(t_game *game, int row, int col, char tile)
{
	game->player.pos.x = (float)col + 0.5f;
	game->player.pos.y = (float)row + 0.5f;
	set_player_angle(game, tile);
	game->map->grid[row][col] = '0';
}

int	find_player(t_game *game)
{
	int	row;
	int	col;
	int	count;

	row = 0;
	count = 0;
	while (game->map->grid[row])
	{
		col = 0;
		while (game->map->grid[row][col])
		{
			if (is_player_char(game->map->grid[row][col]))
			{
				set_player_position(game, row, col, game->map->grid[row][col]);
				count++;
			}
			col++;
		}
		row++;
	}
	return (count != 1);
}
