/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 18:02:23 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/01 18:05:37 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_texture1(t_data *data)
{
	t_img		*north;
	t_img		*south;

	north = &data->north;
	south = &data->south;
	north->img = mlx_xpm_file_to_image(data->mlx, NPATH,
			&north->width, &north->height);
	if (north->img == NULL)
		ft_error(data, "cub3d: Error: mlx img init failed\n");
	north->data = mlx_get_data_addr(north->img, &north->bpp,
			&north->size_line, &north->endian);
	if (north->data == NULL)
		ft_error(data, "cub3d: Error: mlx get data address failed\n");
	south->img = mlx_xpm_file_to_image(data->mlx, SPATH,
			&south->width, &south->height);
	if (south->img == NULL)
		ft_error(data, "cub3d: Error: mlx img init failed\n");
	south->data = mlx_get_data_addr(south->img, &south->bpp,
			&south->size_line, &south->endian);
	if (south->data == NULL)
		ft_error(data, "cub3d: Error: mlx get data address failed\n");
}

static void	init_texture2(t_data *data)
{
	t_img		*east;
	t_img		*west;

	east = &data->east;
	west = &data->west;
	east->img = mlx_xpm_file_to_image(data->mlx, EPATH,
			&east->width, &east->height);
	if (east->img == NULL)
		ft_error(data, "cub3d: Error: mlx img failed\n");
	east->data = mlx_get_data_addr(east->img, &east->bpp,
			&east->size_line, &east->endian);
	if (east->data == NULL)
		ft_error(data, "cub3d: Error: mlx get data address failed\n");
	west->img = mlx_xpm_file_to_image(data->mlx, WPATH,
			&west->width, &west->height);
	if (west->img == NULL)
		ft_error(data, "cub3d: Error: mlx img failed\n");
	west->data = mlx_get_data_addr(west->img, &west->bpp,
			&west->size_line, &west->endian);
	if (west->data == NULL)
		ft_error(data, "cub3d: Error: mlx get data address failed\n");
}

void	init_texture(t_data *data)
{
	init_texture1(data);
	init_texture2(data);
}
