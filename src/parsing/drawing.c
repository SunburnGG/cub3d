/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 18:21:53 by dkittaya          #+#    #+#             */
/*   Updated: 2025/01/15 16:00:49 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	put_pixel(int x, int y, int color, t_data *data)
{
	int		index;

	if (x >= WIDTH || y >= HEIGHT || x < 0 || y < 0)
		return ;
	index = y * data->size_line + x * data->bpp / 8;
	data->pixel[index] = color & 0xFF;
	data->pixel[index + 1] = (color >> 8) & 0xFF;
	data->pixel[index + 2] = (color >> 16) & 0xFF;
}

void	draw_square(int x, int y, int size, int color, t_data *data)
{
	int	i;

	i = -1;
	while (++i <= size)
		put_pixel(x + i, y, color, data);
	i = -1;
	while (++i <= size)
		put_pixel(x, y + i, color, data);
	i = -1;
	while (++i <= size)
		put_pixel(x + size, y + i, color, data);
	i = -1;
	while (++i <= size)
		put_pixel(x + i, y + size, color, data);
}

void	draw_map(t_data *data)
{
	int			x;
	int			y;
	char		**map;
	const int	color = 0x00FF00;

	y = -1;
	map = data->map;
	while (map[++y])
	{
		x = -1;
		while (map[y][++x])
		{
			if (map[y][x] == '1')
				draw_square(x * BLOCK, y * BLOCK, BLOCK, color, data);
		}
	}
}

void	ft_draw_line(t_data *data, int x1, int y1, int x2, int y2, int color)
{
	int	step;
	int	x;
	int	y;
	int	i;
	int	delta_x;
	int	delta_y;

	delta_x = x2 - x1;
	delta_y = y2 - y1;
	if (abs(delta_x) >= abs(delta_y))
		step = abs(delta_x);
	else
		step = abs(delta_y);
	printf("x %d y %d ax %d ay %d\n", x1, y1, x2, y2);
	delta_x = delta_x / step;
	delta_y = delta_y / step;
	x = x1;
	y = x2;
	i = 0;
	while (i < step)
	{
		put_pixel(x, y, color, data);
		x += delta_x;
		y += delta_y;
		i++;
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
			put_pixel(i, j, 0x000000, data);
			++j;
		}
		++i;
	}
}

int	touch(float x, float y, t_data *data)
{
	int	px;
	int	py;

	px = x / BLOCK;
	py = y / BLOCK;
	{
	if (data->map[py][px] == '1')
		return (1);
	}
	return (0);
}

void	draw_rays(t_data *data, float angle, float *ray_x, float *ray_y)
{
	int	i;
	float x;
	float y;

	i = 0;
	x = data->player.x;
	y = data->player.y;
	while (!touch(x, y, data))
	{
		if (DEBUG)
			put_pixel(x, y, 0x00FF00, data);
		x += cos(angle);
		y += sin(angle);
		++i;
	}
	*ray_x = x;
	*ray_y = y;
}

static float	get_dist(float x1, float y1, float x2, float y2, t_data *data)
{
	float	delta_x;
	float	delta_y;
	float	angle;
	float	dist;

	delta_x = x2 - x1;
	delta_y = y2 - y1;
	angle = atan2(delta_y, delta_x) - data->player.angle;
	dist = (sqrt(delta_x * delta_x + delta_y * delta_y) * cos(angle));
    return (dist);
}

void	draw_pov(t_data *data, float angle, float x_ray, float y_ray, int i)
{
	float	dist;
	float	height;
	int		y;
	int		end;

	dist = get_dist(data->player.x, data->player.y, x_ray, y_ray, data);
	height = (BLOCK / dist) * (WIDTH / 2);
	y = (HEIGHT - height) / 2;
	end = y + height;
	while (y < end)
	{
		if (!DEBUG)
		{
			put_pixel(i, y, 0xFFFF00, data);
		}
		++y;
	}
	(void)angle;
}

// DRAWING CEILING //
void	draw_ceiling(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < HEIGHT / 2)
	{
		j = 0;
		while (j < WIDTH)
		{
			put_pixel(j, i, 0x0000FF, data);
			++j;
		}
		++i;
	}
}

void	draw_floor(t_data *data)
{
	int	i;
	int	j;

	i = HEIGHT / 2;
	while (i < HEIGHT)
	{
		j = 0;
		while (j < WIDTH)
		{
			put_pixel(j, i, 0xFF00FF, data);
			++j;
		}
		++i;
	}
}
