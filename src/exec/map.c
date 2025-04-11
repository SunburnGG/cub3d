/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/16 18:24:03 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/11 21:12:11 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	**get_map(void)
{
	char	**map;

	map = malloc(sizeof(char *) * 11);
	map[0] = ft_strdup("111111111111111");
	map[1] = ft_strdup("100000000001001");
	map[2] = ft_strdup("100111000000001");
	map[3] = ft_strdup("100000100010001");
	map[4] = ft_strdup("100000000000001");
	map[5] = ft_strdup("100000000000001");
	map[6] = ft_strdup("100001000010001");
	map[7] = ft_strdup("100000000010001");
	map[8] = ft_strdup("100000000010001");
	map[9] = ft_strdup("111111111111111");
	map[10] = NULL;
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
