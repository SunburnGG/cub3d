/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 18:07:53 by dkittaya          #+#    #+#             */
/*   Updated: 2025/03/31 16:37:18 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

int	draw_loop(t_data *data)
{
	t_player	*player;

	player = &data->player;
	move_player(data, player);
	clear_img(data);
	if (!DEBUG)
	{
		draw_ceiling(data);
		draw_floor(data);
	}
	if (DEBUG)
	{
		draw_square(player->x, player->y, 10, 0xFF0000, data);
		draw_map(data);
	}
	
	int	i = 0;
	float fov = FOV * PI / 180;
	float angle = player->angle - fov / 2;
	float	ray_x;
	float	ray_y;
	
	int		hit_ray;
	
	ray_x = 0;
	ray_y = 0;

	while (i < WIDTH)
	{
		printf("angle %f\n", player->angle);
		draw_rays(data, angle, &ray_x, &ray_y, &hit_ray);
		draw_pov(data, angle, ray_x, ray_y, i);
		angle += fov / WIDTH;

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
