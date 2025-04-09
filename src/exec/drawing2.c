/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 16:32:03 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/09 16:46:17 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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
			put_pixel(j, i, 0x0, &data->render);
			++j;
		}
		++i;
	}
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
	draw_debug(data);
	raycaster(data, player);
	mlx_put_image_to_window(data->mlx, data->win, data->render.img, 0, 0);
	return (0);
}
