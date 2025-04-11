/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/28 18:36:22 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/11 21:10:14 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define DEBUG 0

# define WIDTH 1280
# define HEIGHT 720
# define COLS 15
# define ROWS 10

# define FOV 66
# define BLOCK 64

# define MV_SPEED 3
# define ANG_SPEED 0.02

# define W 119
# define A 97
# define S 115
# define D 100
# define J 106
# define L 108
# define ESC 65307
# define LEFT 65361
# define RIGHT 65363

# define HORIZONTAL 0
# define VERTICAL 1

# define PI 3.14159265359

# define NPATH "./texture/north.xpm"
# define SPATH  "./texture/south.xpm"
# define EPATH  "./texture/east.xpm"
# define WPATH  "./texture/west.xpm"

# include "libft.h"
# include "../minilibx-linux/mlx.h"
# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include <math.h>
# include <stdint.h>

typedef struct s_ray
{
	double	ray_x;
	double	ray_y;
	double	hx;
	double	hy;
	double	vx;
	double	vy;
	int		hit;
}				t_ray;

typedef struct s_hor
{
	double	x;
	double	y;
	double	x_step;
	double	y_step;
}				t_hor;

typedef struct s_ver
{
	double	x;
	double	y;
	double	x_step;
	double	y_step;
}				t_ver;

typedef struct s_img
{
	void	*img;
	char	*data;
	int		bpp;
	int		size_line;
	int		endian;	
	int		width;
	int		height;
	char	*path;
}				t_img;

typedef struct s_player
{
	double	x;
	double	y;
	double	angle;
	bool	key_up;
	bool	key_down;
	bool	key_left;
	bool	key_right;
	bool	rota_left;
	bool	rota_right;
}				t_player;

typedef struct s_draw
{
	int		start;
	int		end;
	double	dist;
	double	line_height;
	double	wallx;
	int		texx;
	int		texy;
	double	step;
	double	texpos;
}				t_draw;

typedef struct s_data
{
	void		*mlx;
	void		*win;
	char		**map;
	t_ray		ray;
	t_hor		hor;
	t_ver		ver;
	t_img		render;
	t_img		north;
	t_img		south;
	t_img		east;
	t_img		west;
	t_player	player;
	t_draw		draw;
}				t_data;

// MLX
void		init_data(t_data *data);

// PLAYER
void		init_player(t_player *player);
int			key_press(int keycode, t_data *data);
int			key_release(int keycode, t_player *player);
void		move_player(t_data *data, t_player *player);

// RAYCAST
void		init_ray(t_ray *ray);
void		raycaster(t_data *data, t_player *player);
void		find_hor_inter(t_data *data, double angle);
void		find_ver_inter(t_data *data, double angle);
int			touch(double x, double y, t_data *data);
void		draw_rays(t_data *data, double angle);
void		draw_pov(t_data *data, double angle, int n_ray);

// TEXTURE
void		init_texture(t_data *data);
uint32_t	get_color(t_data *data, double angle, int texx, int texy);

// DRAWING
void		put_pixel(int x, int y, int color, t_img *img);
void		clear_img(t_data *data);
void		draw_ceiling(t_data *data);
void		draw_floor(t_data *data);
int			draw_loop(t_data *data);

// MAP
char		**get_map(void);
void		free_map(char **map);

// CLEANING
void		clean(t_data *data);

// ERROR
void		ft_error(t_data *data, char *str);

// DEBUG
void		draw_debug(t_data *data);
void		draw_square64(t_data *data, int x, int y, int color);
void		draw_square10(t_data *data, int x, int y, int color);
void		draw_map(t_data *data);

#endif
