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

void	init_texture(t_data *data)
{
	t_img		*north;
	t_img		*south;
	t_img		*east;
	t_img		*west;

	north = &data->north;
	south = &data->south;
	east = &data->east;
	west = &data->west;
	north->img = mlx_xpm_file_to_image(data->mlx, NPATH,
			&north->width, &north->height);
	north->data = mlx_get_data_addr(north->img, &north->bpp,
			&north->size_line, &north->endian);
	south->img = mlx_xpm_file_to_image(data->mlx, SPATH,
			&south->width, &south->height);
	south->data = mlx_get_data_addr(south->img, &south->bpp,
			&south->size_line, &south->endian);
	east->img = mlx_xpm_file_to_image(data->mlx, EPATH,
			&east->width, &east->height);
	east->data = mlx_get_data_addr(east->img, &east->bpp,
			&east->size_line, &east->endian);
	west->img = mlx_xpm_file_to_image(data->mlx, WPATH,
			&west->width, &west->height);
	west->data = mlx_get_data_addr(west->img, &west->bpp,
			&west->size_line, &west->endian);
}
