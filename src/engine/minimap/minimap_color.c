/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_color.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 16:05:00 by lukgabri          #+#    #+#             */
/*   Updated: 2025/10/24 16:01:50 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	tex_pixel(t_texinfo *tex, int x, int y)
{
	unsigned char	*ptr;
	int				offset;
	int				color;

	offset = y * tex->line_length + x * (tex->bpp / 8);
	ptr = (unsigned char *)(tex->addr + offset);
	if (tex->bpp < 24)
		return (0);
	if (tex->endian != 0)
		color = (ptr[0] << 16) | (ptr[1] << 8) | ptr[2];
	else
		color = (ptr[2] << 16) | (ptr[1] << 8) | ptr[0];
	return (color & 0x00FFFFFF);
}

static void	accumulate_row(t_texinfo *tex, int y, t_color_acc *acc)
{
	int	x;
	int	color;

	x = 0;
	while (x < tex->width)
	{
		color = tex_pixel(tex, x, y);
		acc->sum_r += (color >> 16) & 0xFF;
		acc->sum_g += (color >> 8) & 0xFF;
		acc->sum_b += color & 0xFF;
		acc->samples++;
		x++;
	}
}

static int	average_texture_color(t_texinfo *tex, int *color_out)
{
	t_color_acc	acc;
	int			y;

	if (!tex || !color_out || tex->width <= 0 || tex->height <= 0)
		return (1);
	acc.sum_r = 0;
	acc.sum_g = 0;
	acc.sum_b = 0;
	acc.samples = 0;
	y = 0;
	while (y < tex->height)
	{
		accumulate_row(tex, y, &acc);
		y++;
	}
	if (acc.samples == 0)
		return (1);
	*color_out = ((acc.sum_r / acc.samples) << 16) | ((acc.sum_g
				/ acc.samples) << 8) | (acc.sum_b / acc.samples);
	*color_out &= 0x00FFFFFF;
	return (0);
}

static int	fetch_texture_color(t_game *game, int *color_out)
{
	t_texinfo	tex;
	void		*image;
	int			result;

	if (!game->mlx || !game->map->no_texture)
		return (1);
	image = mlx_xpm_file_to_image(game->mlx, game->map->no_texture, &tex.width,
			&tex.height);
	if (!image)
		return (1);
	tex.addr = mlx_get_data_addr(image, &tex.bpp, &tex.line_length,
			&tex.endian);
	result = 1;
	if (tex.addr)
		result = average_texture_color(&tex, color_out);
	mlx_destroy_image(game->mlx, image);
	return (result);
}

void	update_minimap_wall_color(t_game *game)
{
	int	color;

	if (!game)
		return ;
	color = DEFAULT_MINIMAP_WALL_COLOR;
	if (!fetch_texture_color(game, &color))
		game->map->minimap_wall_color = color;
	else
		game->map->minimap_wall_color = DEFAULT_MINIMAP_WALL_COLOR;
}
