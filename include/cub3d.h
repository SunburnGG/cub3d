/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/28 18:36:22 by dkittaya          #+#    #+#             */
/*   Updated: 2024/12/09 17:33:38 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define WIDTH 1280
# define HEIGHT 720

# define W 119
# define A 97
# define S 115
# define D 100
# define J 106
# define L 108
# define LEFT 65361
# define RIGHT 65363

# define PI 3.14159265359

# include "libft.h"
# include "../minilibx-linux/mlx.h"
# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include <math.h>

typedef struct s_player
{
	float	x;
	float	y;
	bool	key_up;
	bool	key_down;
	bool	key_left;
	bool	key_right;
}				t_player;

typedef struct	s_data
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*pixel;
	int			bpp;
	int			size_line;
	int			endian;
	t_player	player;
}				t_data;

void	init_player(t_player *player);
int		key_press(int keycode, t_player *player);
int		key_release(int keycode, t_player *player);
void	move_player(t_player *player);

#endif
