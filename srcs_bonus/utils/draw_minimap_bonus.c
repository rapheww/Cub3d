/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_minimap.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/30 12:10:59 by rchaumei          #+#    #+#             */
/*   Updated: 2026/04/30 12:16:31 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static void	draw_square(t_minimap m, int size, int color, t_game *game)
{
	int	i;
	int	x;
	int	y;

	x = m.map_x;
	y = m.map_y;
	i = -1;
	while (++i < size)
		put_pixel(x + i, y, color, game);
	i = -1;
	while (++i < size)
		put_pixel(x + i, y + size - 1, color, game);
	i = -1;
	while (++i < size)
		put_pixel(x, y + i, color, game);
	i = -1;
	while (++i < size)
		put_pixel(x + size - 1, y + i, color, game);
}

static void	draw_full_square(int x, int y, int color, t_game *game)
{
	int	i;
	int	j;
	int	size;

	size = 15;
	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			put_pixel(x + j, y + i, color, game);
			j++;
		}
		i++;
	}
}

static void	draw_bg(t_minimap m, int color, t_game *game)
{
	int	i;
	int	j;
	int	size;
	int	x;
	int	y;

	x = m.map_x;
	y = m.map_y;
	size = ((m.range * 2 + 1) * 15);
	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			put_pixel(x + j, y + i, color, game);
			j++;
		}
		i++;
	}
}

static void	draw_wall(t_map *map, t_minimap mini, t_game *game)
{
	if (map->map[mini.y][mini.x] == '1')
	{
		draw_full_square(mini.map_x + (mini.x - (int)mini.player_x + mini.range)
			* 15, mini.map_y + (mini.y - (int)mini.player_y + mini.range) * 15,
			0xA9A9A9, game);
	}
	if (map->map[mini.y][mini.x] == 'A')
	{
		draw_full_square(mini.map_x + (mini.x - (int)mini.player_x + mini.range)
			* 15, mini.map_y + (mini.y - (int)mini.player_y + mini.range) * 15,
			0xDFAF2C, game);
	}
	if (map->map[mini.y][mini.x] == 'D')
	{
		if (game->doors[mini.y][mini.x].open == 1.0)
			draw_full_square(mini.map_x + (mini.x - (int)mini.player_x
					+ mini.range) * 15, mini.map_y + (mini.y
					- (int)mini.player_y + mini.range) * 15, 0x6aa84f, game);
		else
			draw_full_square(mini.map_x + (mini.x - (int)mini.player_x
					+ mini.range) * 15, mini.map_y + (mini.y
					- (int)mini.player_y + mini.range) * 15, 0xcc0000, game);
	}
}

void	draw_map(t_map *map, t_game *game)
{
	t_minimap	m;

	m.pos_x = 10;
	m.range = 6;
	m.pos_y = HEIGHT - ((m.range * 2 + 1) * 15) - 15;
	m.map_x = m.pos_x + 10;
	m.map_y = m.pos_y - 15;
	m.player_x = game->player.x / 64.0;
	m.player_y = game->player.y / 64.0;
	m.y = m.player_y - m.range;
	draw_bg(m, 0xDCDCDC, game);
	while (m.y <= m.player_y + m.range)
	{
		m.x = m.player_x - m.range;
		while (m.x <= m.player_x + m.range)
		{
			if (m.y >= 0 && m.y < map->height && m.x >= 0 && m.x < map->width)
				draw_wall(map, m, game);
			m.x++;
		}
		m.y++;
	}
	draw_full_square(m.map_x + m.range * 15, m.map_y + m.range * 15, 0x606060,
		game);
	draw_square(m, ((m.range * 2 + 1) * 15), 0x000000, game);
}
