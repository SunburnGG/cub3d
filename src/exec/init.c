/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 16:41:49 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/11 21:10:21 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_ray(t_ray *ray)
{
	ray->ray_x = 0;
	ray->ray_y = 0;
	ray->hx = 0;
	ray->hy = 0;
	ray->vx = 0;
	ray->vy = 0;
	ray->hit = -1;
}

void	init_data(t_data *data)
{
	init_player(&data->player);
	init_ray(&data->ray);
	data->map = get_map();
	data->mlx = mlx_init();
	if (data->mlx == NULL)
		ft_error(data, "cub3d: Error: mlx init failed\n");
	data->win = mlx_new_window(data->mlx, WIDTH, HEIGHT, "cub3d");
	if (data->win == NULL)
		ft_error(data, "cub3d: Error: mlx window init failed\n");
	data->render.img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
	if (data->render.img == NULL)
		ft_error(data, "cub3d: Error: mlx img init failed\n");
	data->render.data = mlx_get_data_addr(data->render.img,
			&data->render.bpp, &data->render.size_line, &data->render.endian);
	if (data->render.data == NULL)
		ft_error(data, "cub3d: Error: mlx get data address failed\n");
	init_texture(data);
}
