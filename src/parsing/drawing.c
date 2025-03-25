/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 18:21:53 by dkittaya          #+#    #+#             */
/*   Updated: 2025/03/25 17:56:01 by dkittaya         ###   ########.fr       */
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
			draw_square(x * BLOCK, y * BLOCK, BLOCK, 0x0000FF, data);
	}
	y = -1;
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

void ft_draw_line(t_data *data, int x1, int y1, int x2, int y2, int color)
{
    int step;
    int x;
    int y;
    int i;
    int delta_x;
    int delta_y;
    
    delta_x = x2 - x1;
    delta_y = y2 - y1;
    if (abs(delta_x) >= abs(delta_y))
        step = abs(delta_x);
    else
        step = abs(delta_y);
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
	if (px < 0 || py < 0 || px >= COLS || py >= ROWS)
		return (1);
	if (data->map[py][px] == '1')
		return (1);
	return (0);
}

void	find_horiz_intersection(t_data *data, float angle, float *hx, float *hy)
{
	float	y_step;
	float	x_step;
	float	y;
	float	x;

	y = floor(data->player.y / BLOCK) * BLOCK;
	if (angle > 0 && angle < PI)
		y -= BLOCK;

	x = data->player.x + (y - data->player.y) / tan(angle);

	y_step = BLOCK;
	if ((angle > PI && angle < 2 * PI))
		y_step *= -1;
	
	x_step = y_step / tan(angle);
	if ((angle > PI / 2 && angle < 3 * PI / 2) && x_step > 0)
		x_step *= -1;
	if (!(angle > PI / 2 && angle < 3 * PI / 2) && x_step < 0)
		x_step *= -1;
	
	if (!(angle > 0 && angle < PI))
	{
		while (!touch(x, y - 1, data))
		{
			x += x_step;
			y += y_step;
		}
	}
	else
	{
		while (!touch(x, y, data))
		{
			x += x_step;
			y += y_step;
		}
	}
	*hx = x;
	*hy = y;
}

void	find_vert_intersection(t_data *data, float angle, float *vx, float *vy)
{
	float	x_step;
	float	y_step;
	float	x;
	float	y;

	x = floor(data->player.x / BLOCK) * BLOCK;
	if ((angle > 0 && angle < PI / 2) || (angle > (3 * PI) / 2 && angle < 2 * PI))
		x += BLOCK;
	
	y = data->player.y + (x - data->player.x) * tan(angle);
	
	x_step = BLOCK;
	if (angle > PI / 2 && angle < 3 * PI / 2) // left
		x_step *= -1;
	
	y_step = x_step * tan(angle);

	if ((angle > PI && angle < 2 * PI) && y_step > 0) // up
		y_step *= -1;
	if ((angle > 0 && angle < PI) && y_step < 0) // down
		y_step *= -1;

	if (angle > PI / 2 && angle <= 3 * PI / 2)
	{
		while (!touch(x - 1, y, data))
		{
			x += x_step;
			y += y_step;
		}
	}
	else
	{
		while (!touch(x, y, data))
		{
			x += x_step;
			y += y_step;
		}
	}
		
	*vx = x;
	*vy = y;
}

void	draw_rays(t_data *data, float angle, float *ray_x, float *ray_y, int *hit)
{
	float hx, hy, vx, vy;
	float dist_h;
	float dist_v;

	int	i = 0;
	int	dof = 100;
	float	x, y;
	
	x = data->player.x;
	y = data->player.y;
	while (i < dof)
	{
		if (DEBUG)
			put_pixel(x, y, 0xFFFFFF, data);	
		x += cos(angle);
		y += sin(angle);
		++i;
	}
	find_horiz_intersection(data, angle, &hx, &hy);
	find_vert_intersection(data, angle, &vx, &vy);

	// draw_square((int)round(hx), (int)round(hy), 4, 0xFFFFFF, data);
	// draw_square((int)round(vx), (int)round(vy), 4, 0xFF00FF, data);
	
	// *ray_x = hx;
	// *ray_y = hy;
	// draw_square((int)round(*ray_x), (int)round(*ray_y), 4, 0xFF00FF, data);
	
	dist_h = hypot(hx - data->player.x, hy - data->player.y);
	dist_v = hypot(vx - data->player.x, vy - data->player.y);

	if (dist_h < dist_v)
	{
		*ray_x = hx;
		*ray_y = hy;
		*hit = HORIZONTAL;
	}
	else
	{
		*ray_x = vx;
		*ray_y = vy;
		*hit = VERTICAL;
	}
	if (DEBUG)
		draw_square((int)round(*ray_x), (int)round(*ray_y), 4, 0xFF00FF, data);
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
	float		dist;
	float		height;
	int			y;
	int			end;
	t_player	*player;

	player = &data->player;
	dist = get_dist(data->player.x, data->player.y, x_ray, y_ray, data);
	height = (BLOCK / dist) * (WIDTH / 2);
	y = (HEIGHT - height) / 2;
	end = y + height;
	while (y < end)
	{
		if (!DEBUG)
			put_pixel(i, y, 0xFFFF00, data);
		++y;
	}
	(void)angle;
}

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
