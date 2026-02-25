/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lukgabri <lukgabri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 16:01:13 by cbotel            #+#    #+#             */
/*   Updated: 2025/10/11 17:34:57 by lukgabri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_img	init_img(void *mlx)
{
	t_img	img;

	ft_bzero(&img, sizeof(t_img));
	img.ptr = mlx_new_image(mlx, WIDTH, HEIGHT);
	if (!img.ptr)
		return (img);
	img.data = mlx_get_data_addr(img.ptr, &img.bpp, &img.size_line,
			&img.endian);
	if (!img.data)
		return (img);
	img.width = WIDTH;
	img.height = HEIGHT;
	return (img);
}

void	put_pixel(t_img *img, int x, int y, int color)
{
	int	index;

	if (x < 0 || y < 0 || x >= img->width || y >= img->height)
		return ;
	index = y * img->size_line + x * (img->bpp / 8);
	img->data[index] = color & 0xFF;
	img->data[index + 1] = (color >> 8) & 0xFF;
	img->data[index + 2] = (color >> 16) & 0xFF;
	if (img->bpp == 32)
		img->data[index + 3] = (color >> 24) & 0xFF;
}

void	clear_image(t_img *img)
{
	int	*ptr;
	int	size;
	int	i;

	ptr = (int *)img->data;
	size = (img->size_line / 4) * img->height;
	i = 0;
	while (i < size)
		ptr[i++] = 0;
}
