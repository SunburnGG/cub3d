/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/28 18:20:22 by dkittaya          #+#    #+#             */
/*   Updated: 2024/12/17 14:44:21 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	**get_map(void)
{
	char	**map;

	map = malloc(sizeof(char *) * 11);
	map[0] = "111111111111111";
	map[1] = "100000000001001";
	map[2] = "100111000000001";
	map[3] = "100000100000001";
	map[4] = "100000000000001";
	map[5] = "100000000000001";
	map[6] = "100001000000001";
	map[7] = "100000000010001";
	map[8] = "100000000000001";
	map[9] = "111111111111111";
	map[10] = NULL;
	return (map);
}

void	init_data(t_data *data)
{
	init_player(&data->player);
	data->map = get_map();
	data->mlx = mlx_init();
	data->win = mlx_new_window(data->mlx, WIDTH, HEIGHT, "cub3d");
	data->img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
	data->pixel = mlx_get_data_addr(data->img,
			&data->bpp, &data->size_line, &data->endian);
	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
}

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

bool	touch(float px, float py, t_data *data)
{
	int	x;
	int	y;

	x = px / BLOCK;
	y = py / BLOCK;
	(void)side;
	if (data->map[y][x] == '1')
	{
		// if (px)
		// 	*side = VER;
		// else if (fmod(y, BLOCK) < 0.001)
		// 	*side = HOR;
		// if (px > py)
		// 	*side = VER;
		// else
		// 	*side = HOR;
		return (true);
	}
	return (false);
}

float	get_dist(float x1, float y1, float x2, float y2, t_data *data)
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

void	draw_rays(t_data *data, t_player *player, float x, int i)
{
	float		x_ray;
	float		y_ray;
	float		cos_ang;
	float		sin_ang;

	x_ray = player->x;
	y_ray = player->y;
	cos_ang = cos(x);
	sin_ang = sin(x);
	while (!touch(x_ray, y_ray, data))
	{
		if (DEBUG)
			put_pixel(x_ray, y_ray, 0xFF0000, data);
		x_ray += cos_ang;
		y_ray += sin_ang;
	}
	float	dist;
	float	height;
	int		y;
	int		end;

	dist = get_dist(player->x, player->y, x_ray, y_ray, data);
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
}

int	draw_loop(t_data *data)
{
	t_player	*player;

	player = &data->player;
	move_player(player);
	clear_img(data);
	if (DEBUG)
	{
		draw_square(player->x, player->y, 10, 0xFF0000, data);
		draw_map(data);
	}

	float	fraction = PI / 3 / WIDTH;
	float	start_x = player->angle - PI / 6;
	int		i = 0;
	while (i < WIDTH)
	{
		draw_rays(data, player, start_x, i);
		start_x += fraction;
		++i;
	}

	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
	return (0);
}

int	main(void)
{
	t_data	data;

	init_data(&data);
	mlx_hook(data.win, 2, 1L << 0, key_press, &data.player);
	mlx_hook(data.win, 3, 1L << 1, key_release, &data.player);
	mlx_loop_hook(data.mlx, draw_loop, &data);
	mlx_loop(data.mlx);
	return (0);
}
