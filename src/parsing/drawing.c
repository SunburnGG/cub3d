/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 18:21:53 by dkittaya          #+#    #+#             */
/*   Updated: 2025/03/18 15:24:30 by dkittaya         ###   ########.fr       */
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

// static void	draw_line(t_data *data, int x1, int y1, int x2, int y2, int color)
// {
// 	int dx, dy, sx, sy, err, e2;

// 	dx = abs(x2 - x1);
// 	dy = abs(y2 - y1);
// 	sx = (x1 < x2) ? 1 : -1;
// 	sy = (y1 < y2) ? 1 : -1;
// 	err = dx - dy;

// 	while (1)
// 	{
// 		put_pixel(x1, y1, color, data); // Dessine le pixel actuel

// 		if (x1 == x2 && y1 == y2)
// 			break;

// 		e2 = 2 * err;
// 		if (e2 > -dy)
// 		{
// 			err -= dy;
// 			x1 += sx;
// 		}
// 		if (e2 < dx)
// 		{
// 			err += dx;
// 			y1 += sy;
// 		}
// 	}
// }


// void ft_draw_line(t_data *data, float x1, float y1, float x2, float y2, int color)
// {
//     float delta_x = x2 - x1;
//     float delta_y = y2 - y1;
//     float step = fmax(fabs(delta_x), fabs(delta_y));
//     float x_inc = delta_x / step;
//     float y_inc = delta_y / step;
//     float x = x1;
//     float y = y1;
    
// 	int	i = 0;
// 	while (i < step)
// 	{
//         put_pixel(x, y, color, data);
//         x += x_inc;
//         y += y_inc;
// 		++i;
//     }
// }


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
	// if (py < 10 || px < 15)
	// 	return (0);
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

	// Déterminer la direction du pas en Y
	y_step = BLOCK;
	if (angle > 0 && angle < PI)
		y_step = -BLOCK;

	// Calculer le pas en X en fonction du Y
	x_step = y_step / tan(angle);

	if (angle > (3 * PI) / 2 && angle < PI && x_step > 0)
		x_step *= -1;
	
	if (angle < (3 * PI) / 2 && angle > PI && x_step < 0)
		x_step *= -1;		
	
	// Trouver la première intersection horizontale
	y = floor(data->player.y / BLOCK) * BLOCK;
	if (angle > 0 && angle < PI)
		y += BLOCK;

	x = data->player.x + (y - data->player.y) / tan(angle);

	// Avancer jusqu'à toucher un mur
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
	float	x_step;
	float	y_step;
	float	x;
	float	y;

	// Déterminer la direction du pas en X
	if (angle < PI)
		x_step = BLOCK;
	else
		x_step = -BLOCK;

	// Calculer le pas en Y en fonction du X
	y_step = x_step * tan(angle);

	// Trouver la première intersection verticale
	x = floor(data->player.x / BLOCK) * BLOCK;
	if (cos(angle) > 0)
		x += BLOCK;

	y = data->player.y + (x - data->player.x) * tan(angle);

	// Avancer jusqu'à toucher un mur
	while (!touch(x - (cos(angle)), y, data))
	{
		x += x_step;
		y += y_step;
	}

	*vx = x;
	*vy = y;
}

void	draw_rays(t_data *data, float angle, float *ray_x, float *ray_y, int *hit_type)
{
	float hx, hy, vx, vy;
	float dist_h;
	float dist_v;

	int	i = 0;
	int	dof = 50;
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
	// printf("angle %f\n", angle);
	// *ray_x = x;
	// *ray_y = y;
	// *hit_type = 1;
	// Trouver les intersections horizontales et verticales
	find_horiz_intersection(data, angle, &hx, &hy);
	// find_vert_intersection(data, angle, &vx, &vy);

	*ray_x = hx;
	*ray_y = hy;

	// Calculer les distances par rapport au joueur
	// dist_h = hypot(hx - data->player.x, hy - data->player.y);
	// dist_h = sqrt(((hx - data->player.x) * (hx - data->player.x)) + ((hy - data->player.y) * (hy - data->player.y)));
	// dist_v = hypot(vx - data->player.x, vy - data->player.y);

	// Comparer les distances pour savoir quel mur est le plus proche
	// if (dist_h < dist_v)
	// {
	// 	*ray_x = hx;
	// 	*ray_y = hy;
	// 	*hit_type = 0;  // Horizontal
	// }
	// else
	// {
	// 	*ray_x = vx;
	// 	*ray_y = vy;
	// 	*hit_type = 1;  // Vertical
	// }
	// // printf("rayx %f rayy %f\n", *ray_x, *ray_y);
	// // draw_line(data, data->player.x, data->player.y, (int)ray_x, (int)ray_y, 0xFFFFFF);
	// // draw_line(data, 50, 50, 200, 200, 0xFFFFFF);
	draw_square(floor(*ray_x), floor(*ray_y), 4, 0xFFFFFF, data);

}


// static void	hor_rays(t_data *data, float angle, float *hx, float *hy)
// {
// 	float	x_step;
// 	float	y_step;
// 	float	x;
// 	float	y;


// 	if (sin(angle) > 0)
// 		y_step = BLOCK;
// 	else
// 		y_step = -BLOCK;
// 	x_step = y_step / tan(angle);
// 	y = floor(data->player.y / BLOCK) * BLOCK;
// 	if (sin(angle) > 0)
// 		y += BLOCK;
// 	x = data->player.x + (y - data->player.y) / tan(angle);
// 	while (!touch(x, y - (sin(angle) < 0), data))
// 	{
// 		x += x_step;
// 		y += y_step;
// 	}
// 	*hx = x;
// 	*hy = y;
// }

// void	draw_rays(t_data *data, float angle, float *ray_x, float *ray_y)
// {
// 	int	i;
// 	float x;
// 	float y;

// 	float	hx, hy;

// 	i = 0;
// 	x = data->player.x;
// 	y = data->player.y;
// 	// int	dof = 10;
// 	// while (i < dof)
// 	// {
// 	// 	if (DEBUG)
// 	// 	{
// 	// 		// put_pixel(x, y, 0xFFFFFF, data);
// 	// 		draw_square(x, y, 3, 0xFFFFFF, data);
// 	// 		// ft_draw_line(data, data->player.x, data->player.y, x, y, 0xFFFFFF);
// 	// 	}
// 	// 	// x += cos(angle);
// 	// 	// y += sin(angle);
// 	// 	x += y / tan(angle);
// 	// 	y += BLOCK;
// 	// 	if (touch(x, y, data))
// 	// 		break ;
// 	// 	++i;
// 	// }
// 	// printf("i is %d\n", i);
// 	hor_rays(data, angle, &hx, &hy);
// 	printf("hx %f hy %f\n", hx, hy);
// 	while (x < hx && y < hy)
// 	{
// 		put_pixel(x, y, 0xFFFFFF, data);
// 		x += cos(angle);
// 		y += sin(angle);
// 	}
// 	*ray_x = hx;
// 	*ray_y = hy;
// }

// void	draw_rays(t_data *data, float angle, float ray_x, float ray_y)
// {
// 	// angle en radian
	
// 	int		dof = 0;
// 	float	atan = (-1 / tan(angle));

// 	int		map_x, map_y;
		
// 	// les offsets sont les les distances entre les intersections
// 	float	x_offset, y_offset;
	
// 	// check horizontal

// 	// regarde vers le bas

// 	printf("angle %f\n", angle);
// 	if (angle > PI)
// 	{
// 		ray_y = (((int)data->player.y >> 6) << 6) - 0.0001;
// 		ray_x = ((data->player.x - ray_y) * atan) + data->player.x;
// 		y_offset = -64;
// 		x_offset = -y_offset * atan;
// 	}

// 	// regarde vers le haut
// 	if (angle < PI)
// 	{
// 		ray_y = (((int)data->player.y >> 6) << 6) + 64;
// 		ray_x = ((data->player.x - ray_y) * atan) + data->player.x;
// 		y_offset = 64;
// 		x_offset = -y_offset * atan;
// 	}

// 	// regarde vers gauche et droite
// 	if (angle == 0 || angle == PI)
// 	{
// 		ray_x = data->player.x;
// 		ray_y = data->player.y;
// 		dof = 8;
// 	}

// 	while (dof < 8)
// 	{
// 		map_x = data->player.x;
// 		map_y = data->player.y;
// 		if (touch(map_x, map_y, data))
// 		{
// 			dof = 8;
// 		}
// 		else
// 		{
// 			map_x += x_offset;
// 			map_y += y_offset;
// 			dof += 1;
// 		}
// 	}
// 	printf("player x %f player y %f ray x %f ray y %f\n", data->player.x, data->player.y, ray_x, ray_y);
// 	ft_draw_line(data, data->player.x, data->player.y, ray_x, ray_y, 0xFFFFFF);
// 	// draw_square(ray_x, ray_y, 5, 0xFFFF00, data);
// 	// printf("rayx %f rayy %f\n", ray_x, ray_y);
// }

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
