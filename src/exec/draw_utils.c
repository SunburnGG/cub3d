/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 16:26:32 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/09 16:36:19 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	put_pixel(int x, int y, int color, t_img *img)
{
	int	offset;

	if (x < 0 || x > WIDTH || y < 0 || y > HEIGHT)
		return ;
	offset = (y * img->size_line) + (x * (img->bpp / 8));
	*((unsigned int *)(offset + img->data)) = color;
}

void	draw_map(t_data *data)
{
	int		x;
	int		y;
	char	**map;

	y = -1;
	map = data->map;
	while (map[++y])
	{
		x = -1;
		while (map[y][++x])
			draw_square64(data, x * BLOCK, y * BLOCK, 0x00FF00);
	}
	y = -1;
	while (map[++y])
	{
		x = -1;
		while (map[y][++x])
		{
			if (map[y][x] == '1')
				draw_square64(data, x * BLOCK, y * BLOCK, 0xFF00FF);
		}
	}
}

void	clear_img(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < WIDTH)
	{
		j = 0;
		while (j < HEIGHT)
		{
			put_pixel(i, j, 0x000000, &data->render);
			++j;
		}
		++i;
	}
}

uint32_t	get_color(t_data *data, double angle, int texx, int texy)
{
	uint32_t	color;
	uint32_t	*pixels;

	if (sin(angle) < 0 && data->ray.hit == HORIZONTAL)
	{
		pixels = (uint32_t *)data->north.data;
		color = pixels[data->north.width * texy + texx];
	}
	else if (sin(angle) > 0 && data->ray.hit == HORIZONTAL)
	{
		pixels = (uint32_t *)data->south.data;
		color = pixels[data->south.width * texy + texx];
	}
	else if (cos(angle) > 0 && data->ray.hit == VERTICAL)
	{
		pixels = (uint32_t *)data->east.data;
		color = pixels[data->east.width * texy + texx];
	}
	else if (cos(angle) < 0 && data->ray.hit == VERTICAL)
	{
		pixels = (uint32_t *)data->west.data;
		color = pixels[data->west.width * texy + texx];
	}
	return (color);
}
