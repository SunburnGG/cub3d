/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/28 18:36:22 by dkittaya          #+#    #+#             */
/*   Updated: 2025/03/31 17:11:36 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define DEBUG 0

# define WIDTH 1280
# define HEIGHT 720
# define COLS 15
# define ROWS 10

# define FOV 70
# define BLOCK 64

# define W 119
# define A 97
# define S 115
# define D 100
# define J 106
# define L 108
# define LEFT 65361
# define RIGHT 65363

# define HORIZONTAL 0
# define VERTICAL 1

# define PI 3.14159265359

# include "libft.h"
# include "../minilibx-linux/mlx.h"
# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include <math.h>

typedef struct s_img
{
	void	*img;
	int		width;
	int		height;
}				t_img;

typedef struct s_player
{
	float	x;
	float	y;
	float	angle;
	bool	key_up;
	bool	key_down;
	bool	key_left;
	bool	key_right;
	bool	rota_left;
	bool	rota_right;
}				t_player;

typedef struct s_data
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*pixel;
	int			bpp;
	int			size_line;
	int			endian;
	char		**map;
	t_img		background;
	t_player	player;
}				t_data;

void	init_player(t_player *player);
int		key_press(int keycode, t_player *player);
int		key_release(int keycode, t_player *player);
void	move_player(t_data *data, t_player *player);

// DRAWING
void	put_pixel(int x, int y, int color, t_data *data);
void	draw_square(int x, int y, int size, int color, t_data *data);
void	draw_map(t_data *data);
void	clear_img(t_data *data);
void	ft_draw_line(t_data *data, int x1, int y1, int x2, int y2, int color);
void	draw_rays(t_data *data, float angle, float *ray_x, float *ray_y, int *hit_type);
// void	draw_rays(t_data *data, float angle, float *ray_x, float *ray_y, int *vertical);
void	draw_pov(t_data *data, float angle, float x_ray, float y_ray, int i);
int		touch(float x, float y, t_data *data);
void	draw_ceiling(t_data *data);
void	draw_floor(t_data *data);

// MAP
char	**get_map(void);

#endif
