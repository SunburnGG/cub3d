/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 18:21:53 by dkittaya          #+#    #+#             */
/*   Updated: 2025/03/12 18:18:17 by dkittaya         ###   ########.fr       */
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

// void ft_draw_line(t_data *data, int x1, int y1, int x2, int y2, int color)
// {
    // int step;
    // int x;
    // int y;
    // int i;
    // int delta_x;
    // int delta_y;
    
    // delta_x = x2 - x1;
    // delta_y = y2 - y1;
    // if (abs(delta_x) >= abs(delta_y))
    //     step = abs(delta_x);
    // else
    //     step = abs(delta_y);
    // delta_x = delta_x / step;
    // delta_y = delta_y / step;
    // x = x1;
    // y = x2;
    // i = 0;
    // while (i < step)
    // {
    //     put_pixel(x, y, color, data);
    //     x += delta_x;
    //     y += delta_y;
    //     i++;
    // }
// }

#include <math.h>

void ft_draw_line(t_data *data, float x1, float y1, float x2, float y2, int color)
{
    float delta_x = x2 - x1;
    float delta_y = y2 - y1;
    float step = fmax(fabs(delta_x), fabs(delta_y)); // Utilisation de fmax pour choisir le plus grand pas
    float x_inc = delta_x / step;
    float y_inc = delta_y / step;
    float x = x1;
    float y = y1;
    
    for (int i = 0; i <= step; i++)
    {
        put_pixel(roundf(x), roundf(y), color, data); // Arrondi les coordonnées pour les convertir en pixels
        x += x_inc;
        y += y_inc;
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
	if (px > ROWS || py > COLS || px < 0 || py < 0)
		return (0);
	printf("px %d py %d\n", px, py);
	if (data->map[py][px] == '1')
		return (1);
	return (0);
}

// void	draw_rays(t_data *data, float angle, float *ray_x, float *ray_y)
// {
// 	int	i;
// 	float x;
// 	float y;

// 	i = 0;
// 	x = data->player.x;
// 	y = data->player.y;
// 	while (!touch(x, y, data))
// 	{
// 		if (DEBUG)
// 			put_pixel(x, y, 0xFFFFFF, data);
// 		x += cos(angle);
// 		y += sin(angle);
// 		++i;
// 	}
// 	*ray_x = x;
// 	*ray_y = y;
// }

void	draw_rays(t_data *data, float angle, float ray_x, float ray_y)
{
	// angle en radian
	
	int		dof = 0;
	float	atan = -1 / tan(angle);

	// int		map_x, map_y;
		
	// les offsets sont les les distances entre les intersections
	float	x_offset, y_offset;
	
	// check horizontal

	// regarde vers le bas

	if (angle > PI)
	{
		ray_y = (((int)data->player.y >> 6) << 6) - 0.0001;
		ray_x = (data->player.x - ray_y) * atan + data->player.x;
		y_offset = -64;
		x_offset = -y_offset * atan;
	}

	// regarde vers le haut
	if (angle < PI)
	{
		ray_y = (((int)data->player.y >> 6) << 6) + 64;
		ray_x = (data->player.x - ray_y) * atan + data->player.x;
		y_offset = 64;
		x_offset = -y_offset * atan;
	}

	// regarde vers gauche et droite
	if (angle == 0 || angle == PI)
	{
		ray_x = data->player.x;
		ray_y = data->player.y;
		dof = 8;
	}

	while (dof < 8)
	{
		// map_x = (int)(ray_x) >> 6;
		// map_y = (int)(ray_y) >> 6;
		if (touch(ray_x, ray_y, data))
		{
			dof = 8;
		}
		else
		{
			ray_x += x_offset;
			ray_y += y_offset;
			dof += 1;
		}
	}
	ft_draw_line(data, data->player.x, data->player.y, ray_x, ray_y, 0xFFFFFF);
	// draw_square(ray_x, ray_y, 5, 0xFFFF00, data);
	// printf("rayx %f rayy %f\n", ray_x, ray_y);
}

// void	draw_rays(t_data *data, float angle, float *ray_x, float *ray_y, int *vertical)
// {
// 	float x_step, y_step;
// 	float x, y;
// 	float vert_x, vert_y, horiz_x, horiz_y;
// 	float vert_dist, horiz_dist;

// 	x = data->player.x;
// 	y = data->player.y;

// 	// Calcul des intersections verticales
// 	if (angle > PI / 2 && angle < 3 * PI / 2)
// 	{
// 		x_step = -BLOCK;
// 		y_step = x_step * tan(angle);
// 	}
// 	else
// 	{
// 		x_step = BLOCK;
// 		y_step = x_step * tan(angle);
// 	}

// 	while (!touch(x, y, data))
// 	{
// 		x += x_step;
// 		y += y_step;
// 	}
// 	vert_x = x + x_step;
// 	vert_y = y + y_step;
// 	vert_dist = sqrt(pow(vert_x - data->player.x, 2) + pow(vert_y - data->player.y, 2));

// 	// Réinitialisation pour le calcul des intersections horizontales
// 	x = data->player.x;
// 	y = data->player.y;

// 	// Calcul des intersections horizontales
// 	if (angle > 0 && angle < PI)
// 	{
// 		y_step = -BLOCK;
// 		x_step = y_step / tan(angle);
// 	}
// 	else
// 	{
// 		y_step = BLOCK;
// 		x_step = y_step / tan(angle);
// 	}

// 	while (!touch(x, y, data))
// 	{
// 		x += x_step;
// 		y += y_step;
// 	}
// 	horiz_x = x + x_step;
// 	horiz_y = y + y_step;
// 	horiz_dist = sqrt(pow(horiz_x - data->player.x, 2) + pow(horiz_y - data->player.y, 2));

// 	// Déterminer la plus proche intersection
// 	if (vert_dist < horiz_dist)
// 	{
// 		*ray_x = vert_x;
// 		*ray_y = vert_y;
// 		*vertical = 1; // Mur vertical
// 	}
// 	else
// 	{
// 		*ray_x = horiz_x;
// 		*ray_y = horiz_y;
// 		*vertical = 0; // Mur horizontal
// 	}
// }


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
		{
			if (player->angle >= 0 && player->angle <= PI)
				put_pixel(i, y, 0xFFFF00, data);
			else
				put_pixel(i, y, 0xFFFFFF, data);
		}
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
