/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 18:21:53 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/09 16:32:22 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static double	get_wallx(t_ray *ray)
{
	double	wallx;

	if (ray->hit == HORIZONTAL)
		wallx = fmod(ray->ray_x, BLOCK) / BLOCK;
	else
		wallx = fmod(ray->ray_y, BLOCK) / BLOCK;
	return (wallx);
}

static int	get_texx(t_ray *ray, double angle, double wallx)
{
	int	texx;

	texx = (int)(wallx * BLOCK);
	if (ray->hit == HORIZONTAL && sin(angle) > 0)
		texx = BLOCK - texx - 1;
	if (ray->hit == VERTICAL && cos(angle) < 0)
		texx = BLOCK - texx - 1;
	return (texx);
}

static double	get_dist(t_player *player, t_ray *ray)
{
	double	delta_x;
	double	delta_y;
	double	angle;
	double	dist;

	delta_x = ray->ray_x - player->x;
	delta_y = ray->ray_y - player->y;
	angle = atan2(delta_y, delta_x) - player->angle;
	dist = (sqrt(delta_x * delta_x + delta_y * delta_y) * cos(angle));
	return (dist);
}

static void	get_height(t_data *data)
{
	t_draw	*draw;

	draw = &data->draw;
	draw->dist = get_dist(&data->player, &data->ray);
	draw->line_height = (BLOCK / draw->dist) * WIDTH / 2;
	draw->start = (HEIGHT - draw->line_height) / 2;
	draw->end = draw->start + draw->line_height;
}

void	draw_pov(t_data *data, double angle, int n_ray, int hit)
{
	uint32_t	color;
	t_draw		*draw;

	draw = &data->draw;
	get_height(data);
	draw->wallx = get_wallx(&data->ray);
	draw->texx = get_texx(&data->ray, angle, draw->wallx);
	draw->step = (double)BLOCK / draw->line_height;
	draw->texpos = (draw->start - HEIGHT / 2 + draw->line_height / 2)
		* draw->step;
	while (draw->start < draw->end)
	{
		draw->texy = (int)draw->texpos & (BLOCK - 1);
		draw->texpos += draw->step;
		color = get_color(data, angle, draw->texx, draw->texy);
		if (!DEBUG)
			put_pixel(n_ray, draw->start, color, &data->render);
		++draw->start;
	}
}
