/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 19:52:44 by lchambos          #+#    #+#             */
/*   Updated: 2026/04/30 17:51:43 by lchambos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	is_walkable(t_game *g, float x, float y)
{
	int		map_x;
	int		map_y;
	char	tile;

	map_x = (int)(x / 64);
	map_y = (int)(y / 64);
	tile = g->map->map[map_y][map_x];
	if (tile == '1' || tile == 'A')
		return (1);
	if (tile == 'D')
	{
		if (g->doors[map_y][map_x].open < 0.9)
			return (1);
	}
	return (0);
}

static void	move_forward_backward(t_game *g, float speed)
{
	float	new_x;
	float	new_y;

	if (g->player.key_w)
	{
		new_x = g->player.x + g->cos_angle * speed;
		new_y = g->player.y + g->sin_angle * speed;
		if (!is_walkable(g, new_x, g->player.y))
			g->player.x = new_x;
		if (!is_walkable(g, g->player.x, new_y))
			g->player.y = new_y;
	}
	if (g->player.key_s)
	{
		new_x = g->player.x - g->cos_angle * speed;
		new_y = g->player.y - g->sin_angle * speed;
		if (!is_walkable(g, new_x, g->player.y))
			g->player.x = new_x;
		if (!is_walkable(g, g->player.x, new_y))
			g->player.y = new_y;
	}
}

static void	move_strafe(t_game *g, float speed)
{
	float	new_x;
	float	new_y;

	if (g->player.key_a)
	{
		new_x = g->player.x + g->sin_angle * speed;
		new_y = g->player.y - g->cos_angle * speed;
		if (!is_walkable(g, new_x, g->player.y))
			g->player.x = new_x;
		if (!is_walkable(g, g->player.x, new_y))
			g->player.y = new_y;
	}
	if (g->player.key_d)
	{
		new_x = g->player.x - g->sin_angle * speed;
		new_y = g->player.y + g->cos_angle * speed;
		if (!is_walkable(g, new_x, g->player.y))
			g->player.x = new_x;
		if (!is_walkable(g, g->player.x, new_y))
			g->player.y = new_y;
	}
}

void	move_with_angle(t_game *g, float speed)
{
	g->cos_angle = g->player.dir_x;
	g->sin_angle = g->player.dir_y;
	move_forward_backward(g, speed);
	move_strafe(g, speed);
}
