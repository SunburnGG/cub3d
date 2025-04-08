/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 18:02:23 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/01 18:05:37 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	display_background(t_data *data)
{
	int		i;
	int		j;
	char	*path = "../Textures/grass.xpm";

	i = 1;
	data->wall.img = mlx_xpm_file_to_image(data->mlx, path, &data->wall.width, &data->wall.height);
	while (i < ft_strlen(data->map[0]) - 1)
	{
		j = 1;
		while (j < map_height(data->map) - 1)
		{
			mlx_put_image_to_window(data->mlx, data->win, data->wall.img, PIXELS * i, PIXELS * j);
			j++;
		}
		i++;
	}
	return (0);
}
