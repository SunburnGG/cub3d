/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 16:19:54 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/09 17:15:44 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	raycaster(t_data *data, t_player *player)
{
	int		n_ray;
	double	fov;
	double	angle;

	n_ray = 0;
	fov = FOV * PI / 180;
	angle = player->angle - (fov / 2);
	while (n_ray < WIDTH)
	{
		draw_rays(data, angle);
		draw_pov(data, angle, n_ray);
		angle += fov / WIDTH;
		++n_ray;
	}
}

void	draw_rays(t_data *data, double angle)
{
	double	dist_h;
	double	dist_v;
	t_ray	*ray;

	ray = &data->ray;
	find_hor_inter(data, angle);
	find_ver_inter(data, angle);
	dist_h = hypot(ray->hx - data->player.x, ray->hy - data->player.y);
	dist_v = hypot(ray->vx - data->player.x, ray->vy - data->player.y);
	if (dist_h < dist_v)
	{
		ray->ray_x = ray->hx;
		ray->ray_y = ray->hy;
		ray->hit = HORIZONTAL;
	}
	else
	{
		ray->ray_x = ray->vx;
		ray->ray_y = ray->vy;
		ray->hit = VERTICAL;
	}
	if (DEBUG)
		draw_square10(data, (int)ray->ray_x, (int)ray->ray_y, 0xFFFF00);
}
