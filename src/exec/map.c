/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 18:24:03 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/24 23:10:52 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	**get_map(void)
{
	char	**map;

	map = malloc(sizeof(char *) * 14);
	map[0] = ft_strdup("111111111111111");
	map[1] = ft_strdup("111111000111111");
	map[2] = ft_strdup("111110000011111");
	map[3] = ft_strdup("111100000001111");
	map[4] = ft_strdup("111000000000111");
	map[5] = ft_strdup("110000000000011");
	map[6] = ft_strdup("100001111100001");
	map[7] = ft_strdup("110000111000011");
	map[8] = ft_strdup("111000010000111");
	map[9] = ft_strdup("111100000001111");
	map[10] = ft_strdup("111110000011111");
	map[11] = ft_strdup("111111000111111");
	map[12] = ft_strdup("111111111111111");
	map[13] = NULL;
	return (map);
}

void	free_map(char **map)
{
	int	i;

	i = 0;
	while (map[i] != NULL)
	{
		free(map[i]);
		++i;
	}
	free(map);
}
