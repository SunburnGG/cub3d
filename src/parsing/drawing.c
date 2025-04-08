/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 18:21:53 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/08 02:11:00 by dkittaya         ###   ########.fr       */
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

void	draw_square(int x, int y, int size, int color, t_data *data)
{
	int	i;

	i = -1;
	while (++i <= size)
		put_pixel(x + i, y, color, &data->render);
	i = -1;
	while (++i <= size)
		put_pixel(x, y + i, color, &data->render);
	i = -1;
	while (++i <= size)
		put_pixel(x + size, y + i, color, &data->render);
	i = -1;
	while (++i <= size)
		put_pixel(x + i, y + size, color, &data->render);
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

int	touch(float x, float y, t_data *data)
{
	int	px;
	int	py;

	px = x / BLOCK;
	py = y / BLOCK;
	if (px < 0 || py < 0 || px >= COLS - 1 || py >= ROWS - 1)
		return (1);
	if (data->map[py][px] == '1')
		return (1);
	return (0);
}

void	find_horiz_intersection(t_data *data, float angle, float *hx, float *hy)
{
	float	x;
	float	y;
	float	x_step;
	float	y_step;
	
	const float	aTan = -1 / (sin(angle) / cos(angle));

	if (sin(angle) < 0) // looking up
	{
		y = (((int)data->player.y >> 6) << 6) - 0.0001;
		x = (data->player.y - y) * aTan + data->player.x;
		y_step = -BLOCK;
		x_step = -y_step * aTan;
	}

	if (sin(angle) > 0) // looking down
	{
		y = (((int)data->player.y >> 6) << 6) + BLOCK + 0.0001;
		x = (data->player.y - y) * aTan + data->player.x;
		y_step = BLOCK;
		x_step = -y_step * aTan;
	}

	if (angle == 0 || angle == PI) // looking left / right
	{
		x = data->player.x;
		y = data->player.y;
	}
	while (!touch(x, y, data))
	{
		x += x_step;
		y += y_step;
	}
	*hx = x;
	*hy = y;
}

void	find_vert_intersection(t_data *data, float angle, float *vx, float *vy)
{
	float	x;
	float	y;
	float	x_step;
	float	y_step;
	
	const float	nTan = -(sin(angle) / cos(angle));

	if (cos(angle) < 0) // looking left
	{
		x = (((int)data->player.x >> 6) << 6) - 0.0001;
		y = (data->player.x - x) * nTan + data->player.y;
		x_step = -BLOCK;
		y_step = -x_step * nTan;
	}

	if (cos(angle) > 0) // looking right
	{
		x = (((int)data->player.x >> 6) << 6) + BLOCK + 0.0001;
		y = (data->player.x - x) * nTan + data->player.y;
		x_step = BLOCK;
		y_step = -x_step * nTan;
	}

	if (angle == 0 || angle == PI)
	{
		x = data->player.x;
		y = data->player.y;
	}
	while (!touch(x, y, data))
	{
		x += x_step;
		y += y_step;
	}
	*vx = x;
	*vy = y;
}

void	draw_rays(t_data *data, double angle, float *ray_x, float *ray_y, int *hit)
{
	float hx, hy, vx, vy;
	float dist_h;
	float dist_v;

	find_horiz_intersection(data, angle, &hx, &hy);
	find_vert_intersection(data, angle, &vx, &vy);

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

static float normalize_relative_angle(double angle)
{
	while (angle > PI)
		angle -= 2 * PI;
	while (angle < -PI)
		angle += 2 * PI;
	return angle;
}


static double	get_dist(float x1, float y1, float x2, float y2, t_data *data)
{
	float	delta_x;
	float	delta_y;
	float	angle;
	float	dist;

	float	angle_diff;
	float	raw_dist;
	float	true_dist;

	delta_x = x2 - x1;
	delta_y = y2 - y1;
	// angle = atan2(delta_y, delta_x) - data->player.angle;
	// dist = (sqrt(delta_x * delta_x + delta_y * delta_y) * cos(angle));
	angle = atan2(delta_y, delta_x);
	angle_diff = normalize_relative_angle(angle - data->player.angle);
	raw_dist = sqrt(delta_x * delta_x + delta_y * delta_y);
	true_dist = raw_dist * cos(angle_diff);
    return (true_dist);
}

void	draw_pov(t_data *data, double angle, float x_ray, float y_ray, int i, int hit)
{
	float		dist;
	float		line_height;
	int			start;
	int			end;
	t_player	*player;

	player = &data->player;
	dist = get_dist(data->player.x, data->player.y, x_ray, y_ray, data);
	line_height = (BLOCK / dist) * WIDTH / 2;
	// line_height = (BLOCK / dist) * (WIDTH / (2.0 * tan(FOV / 2.0)));
	// line_height = fmin(line_height, HEIGHT);
	start = (HEIGHT - line_height) / 2;
	end = start + line_height;

	double	wallx;
	if (hit == HORIZONTAL)
		wallx = fmod(x_ray, BLOCK) / BLOCK;
	else
		wallx = fmod(y_ray, BLOCK) / BLOCK;
		
	int	texx;
	int	texy;
	
	texx = (int)(wallx * BLOCK);
	if (hit == HORIZONTAL && sin(angle) < 0)
		texx = BLOCK - texx - 1;
	if (hit == VERTICAL && cos(angle) > 0)
		texx = BLOCK - texx - 1;

	double	step;
	double	texpos;

	step = (float)BLOCK / line_height;
	texpos = (start - HEIGHT / 2 + line_height / 2) * step;
		
	uint32_t	color;
	uint32_t	*pixels;
	int			y;
	y = start;
	pixels = (uint32_t *)data->wall.data;
	while (y < end)
	{
		texy = (int)texpos & (BLOCK - 1);
		texpos += step;
		color = pixels[data->wall.width * texy + texx];
		if (!DEBUG)
		{
			put_pixel(i, y, color, &data->render);
		}
		++y;
	}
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
			put_pixel(j, i, 0x31D4C6, &data->render);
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
			put_pixel(j, i, 0x808080, &data->render);
			++j;
		}
		++i;
	}
}
