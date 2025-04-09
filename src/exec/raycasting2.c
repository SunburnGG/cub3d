/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 16:51:07 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/09 17:10:21 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	touch(double x, double y, t_data *data)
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

static void	find_hor_util(t_data *data, double angle)
{
	t_hor	*hor;

	hor = &data->hor;
	if (angle == 0 || angle == PI)
	{
		hor->x = data->player.x;
		hor->y = data->player.y;
	}
	while (!touch(hor->x, hor->y, data))
	{
		hor->x += hor->x_step;
		hor->y += hor->y_step;
	}
	data->ray.hx = hor->x;
	data->ray.hy = hor->y;
}

void	find_hor_inter(t_data *data, double angle, double *hx, double *hy)
{
	t_hor	*hor;
	double	atan;

	hor = &data->hor;
	atan = -1 / (sin(angle) / cos(angle));
	if (sin(angle) < 0)
	{
		hor->y = (((int)data->player.y >> 6) << 6) - 0.0001;
		hor->x = (data->player.y - hor->y) * atan + data->player.x;
		hor->y_step = -BLOCK;
		hor->x_step = -hor->y_step * atan;
	}
	if (sin(angle) > 0)
	{
		hor->y = (((int)data->player.y >> 6) << 6) + BLOCK + 0.0001;
		hor->x = (data->player.y - hor->y) * atan + data->player.x;
		hor->y_step = BLOCK;
		hor->x_step = -hor->y_step * atan;
	}
	find_hor_util(data, angle);
}

static void	find_ver_util(t_data *data, double angle)
{
	t_ver	*ver;

	ver = &data->ver;
	if (angle == 0 || angle == PI)
	{
		ver->x = data->player.x;
		ver->y = data->player.y;
	}
	while (!touch(ver->x, ver->y, data))
	{
		ver->x += ver->x_step;
		ver->y += ver->y_step;
	}
	data->ray.vx = ver->x;
	data->ray.vy = ver->y;
}

void	find_ver_inter(t_data *data, double angle, double *vx, double *vy)
{
	t_ver	*ver;
	double	ntan;

	ver = &data->ver;
	ntan = -(sin(angle) / cos(angle));
	if (cos(angle) < 0)
	{
		ver->x = (((int)data->player.x >> 6) << 6) - 0.0001;
		ver->y = (data->player.x - ver->x) * ntan + data->player.y;
		ver->x_step = -BLOCK;
		ver->y_step = -ver->x_step * ntan;
	}
	if (cos(angle) > 0)
	{
		ver->x = (((int)data->player.x >> 6) << 6) + BLOCK + 0.0001;
		ver->y = (data->player.x - ver->x) * ntan + data->player.y;
		ver->x_step = BLOCK;
		ver->y_step = -ver->x_step * ntan;
	}
	find_ver_util(data, angle);
}
