/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 14:16:44 by cbotel            #+#    #+#             */
/*   Updated: 2025/10/11 17:19:40 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	load_xpm_texture(void *mlx, t_tex *t, char *path)
{
	if (!path)
	{
		t->img = NULL;
		t->data = NULL;
		return (0);
	}
	t->img = mlx_xpm_file_to_image(mlx, path, &t->width, &t->height);
	if (!t->img)
	{
		printf("Warning: failed to load texture '%s'\n", path);
		t->data = NULL;
		return (1);
	}
	t->data = (int *)mlx_get_data_addr(t->img, &t->bpp, &t->line_len,
			&t->endian);
	if (!t->data)
	{
		printf("Warning: could not read data from '%s'\n", path);
		mlx_destroy_image(mlx, t->img);
		t->img = NULL;
		return (1);
	}
	return (0);
}

int	init_textures(t_game *g)
{
	load_xpm_texture(g->mlx, &g->map->no_tex, g->map->no_texture);
	load_xpm_texture(g->mlx, &g->map->so_tex, g->map->so_texture);
	load_xpm_texture(g->mlx, &g->map->we_tex, g->map->we_texture);
	load_xpm_texture(g->mlx, &g->map->ea_tex, g->map->ea_texture);
	load_xpm_texture(g->mlx, &g->map->door_tex, g->map->door_texture);
	return (0);
}
