/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 17:19:40 by dkittaya          #+#    #+#             */
/*   Updated: 2025/04/08 19:11:35 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_player(t_player *player)
{
	player->x = 960 / 2;
	player->y = 640 / 2;
	player->angle = 3 * PI / 2;
	player->key_up = false;
	player->key_left = false;
	player->key_down = false;
	player->key_right = false;
	player->rota_left = false;
	player->rota_right = false;
}

static void	rota_player(t_player *player)
{
	if (player->rota_left)
		player->angle -= ANG_SPEED;
	if (player->rota_right)
		player->angle += ANG_SPEED;
	if (player->angle >= 2 * PI)
		player->angle -= 2 * PI;
	if (player->angle < 0)
		player->angle += 2 * PI;
}

static void	move_up_down(t_data *data, t_player *player)
{
	float	cos_ang;
	float	sin_ang;

	cos_ang = cos(player->angle);
	sin_ang = sin(player->angle);
	if (player->key_up)
	{
		if (touch(player->x + (cos_ang * MV_SPEED),
				player->y + (sin_ang * MV_SPEED), data))
		{
			return ;
		}
		player->x += cos_ang * MV_SPEED;
		player->y += sin_ang * MV_SPEED;
	}
	if (player->key_down)
	{
		if (touch(player->x - (cos_ang * MV_SPEED),
				player->y - (sin_ang * MV_SPEED), data))
		{
			return ;
		}
		player->x -= cos_ang * MV_SPEED;
		player->y -= sin_ang * MV_SPEED;
	}
}

static void	move_left_right(t_data *data, t_player *player)
{
	float	cos_ang;
	float	sin_ang;

	cos_ang = cos(player->angle);
	sin_ang = sin(player->angle);
	if (player->key_left)
	{
		if (touch(player->x + (sin_ang * MV_SPEED),
				player->y - (cos_ang * MV_SPEED), data))
		{
			return ;
		}
		player->x += sin_ang * MV_SPEED;
		player->y -= cos_ang * MV_SPEED;
	}
	if (player->key_right)
	{
		if (touch(player->x - (sin_ang * MV_SPEED),
				player->y + (cos_ang * MV_SPEED), data))
		{
			return ;
		}
		player->x -= sin_ang * MV_SPEED;
		player->y += cos_ang * MV_SPEED;
	}
}

void	move_player(t_data *data, t_player *player)
{
	float		cos_ang;
	float		sin_ang;

	cos_ang = cos(player->angle);
	sin_ang = sin(player->angle);
	rota_player(player);
	move_up_down(data, player);
	move_left_right(data, player);
}
