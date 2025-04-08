/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 17:19:40 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/07 13:01:10 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_player(t_player *player)
{
	// player->x = WIDTH / 2;
	// player->y = HEIGHT / 2;
	player->x = 960 / 2;
	player->y = 640 / 2;
	player->angle = 0;

	player->key_up = false;
	player->key_left = false;
	player->key_down = false;
	player->key_right = false;
	
	player->rota_left = false;
	player->rota_right = false;
}

int	key_press(int keycode, t_player *player)
{
	if (keycode == W)
		player->key_up = true;
	if (keycode == A)
		player->key_left = true;
	if (keycode == S)
		player->key_down = true;
	if (keycode == D)
		player->key_right = true;
	if (keycode == J)
		player->rota_left = true;
	if (keycode == L)
		player->rota_right = true;
	if (keycode == ESC)
		exit(0);
	return (0);
}

int	key_release(int keycode, t_player *player)
{
	if (keycode == W)
		player->key_up = false;
	if (keycode == A)
		player->key_left = false;
	if (keycode == S)
		player->key_down = false;
	if (keycode == D)
		player->key_right = false;
	if (keycode == J)
		player->rota_left = false;
	if (keycode == L)
		player->rota_right = false;
	return (0);
}

void	move_player(t_data *data, t_player *player)
{
	const int	mv_speed = 3;
	const float	ang_speed = 0.02;
	float		cos_ang;
	float		sin_ang;

	cos_ang = cos(player->angle);
	sin_ang = sin(player->angle);

	if (player->rota_left)
		player->angle -= ang_speed;
	if (player->rota_right)
		player->angle += ang_speed;
	if (player->angle >= 2 * PI)
		player->angle -= 2 * PI;
	if (player->angle < 0)
		player->angle += 2 * PI;
	
	if (player->key_up)
	{
		if (touch(player->x + (cos_ang * mv_speed), player->y + (sin_ang * mv_speed), data))
			return ;
		player->x += cos_ang * mv_speed;
		player->y += sin_ang * mv_speed;
	}
	if (player->key_left)
	{
		if (touch(player->x + (sin_ang * mv_speed), player->y - (cos_ang * mv_speed), data))
			return ;
		player->x += sin_ang * mv_speed;
		player->y -= cos_ang * mv_speed;
	}
	if (player->key_down)
	{
		if (touch(player->x - (cos_ang * mv_speed), player->y - (sin_ang * mv_speed), data))
			return ;
		player->x -= cos_ang * mv_speed;
		player->y -= sin_ang * mv_speed;
	}
	if (player->key_right)
	{
		if (touch(player->x - (sin_ang * mv_speed), player->y + (cos_ang * mv_speed), data))
			return ;
		player->x -= sin_ang * mv_speed;
		player->y += cos_ang * mv_speed;
	}
}
