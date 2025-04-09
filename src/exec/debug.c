/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 16:33:51 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/09 16:44:59 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_square64(t_data *data, int x, int y, int color)
{
	int	i;
	int	size;

	i = -1;
	size = BLOCK;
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

void	draw_square10(t_data *data, int x, int y, int color)
{
	int	i;
	int	size;

	i = -1;
	size = 10;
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

void	draw_debug(t_data *data)
{
	if (DEBUG)
	{
		draw_square10(data, data->player.x, data->player.y, 0xFF0000);
		draw_map(data);
	}
}
