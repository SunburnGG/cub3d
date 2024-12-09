/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/28 18:20:22 by dkittaya          #+#    #+#             */
/*   Updated: 2024/12/09 17:46:53 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_data(t_data *data)
{
	init_player(&data->player);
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

void	draw_square(int x, int y, int color, t_data *data)
{
	const int	size = 10;
	int			i;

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

int	draw_loop(t_data *data)
{
	t_player *player;

	player = &data->player;
	move_player(player);
	clear_img(data);
	draw_square(player->x / 2, player->y / 2, 0xFF0000, data);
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
