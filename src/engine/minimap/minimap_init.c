/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 17:25:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/11 17:15:12 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	minimap_init(t_game *game)
{
	game->mm_show = 1;
	game->mm_w = MINIMAP_DEFAULT_WIDTH;
	game->mm_h = MINIMAP_DEFAULT_HEIGHT;
	game->mm_x = 10;
	game->mm_y = 10;
	game->mm_frame = 0;
	game->mm_interval = 1;
}

static int	minimap_dimension_cap(int map_cells, int default_px)
{
	int	map_pixels;

	map_pixels = map_cells * MINIMAP_CELL_SIZE;
	if (map_pixels <= 0)
		return (default_px);
	if (map_pixels >= default_px)
		return (default_px);
	return (map_pixels);
}

void	minimap_update_dimensions(t_game *game)
{
	if (!game)
		return ;
	game->mm_w = minimap_dimension_cap(game->map->width, MINIMAP_DEFAULT_WIDTH);
	game->mm_h = minimap_dimension_cap(game->map->height,
			MINIMAP_DEFAULT_HEIGHT);
}
