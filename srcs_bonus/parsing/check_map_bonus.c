/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 21:50:07 by lchambos          #+#    #+#             */
/*   Updated: 2026/05/02 19:38:29 by lchambos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	check_spaces_utils(t_map *map, int y, int x)
{
	if (x > 0 && map->map[y][x - 1] && ft_strchr("NESWDA0", map->map[y][x - 1]))
		return (msg("Invalid map: blank space found.\n", "", 1));
	if (x < map->width - 1 && map->map[y][x + 1] && ft_strchr("NESWAD0",
			map->map[y][x + 1]))
		return (msg("Invalid map: blank space found.\n", "", 1));
	if (y > 0 && map->map[y - 1][x] && ft_strchr("NESWAD0", map->map[y - 1][x]))
		return (msg("Invalid map: blank space found.\n", "", 1));
	if (y < map->height - 1 && map->map[y + 1][x] && ft_strchr("NESWDA0",
			map->map[y + 1][x]))
		return (msg("Invalid map: blank space found.\n", "", 1));
	return (0);
}

int	check_spaces_inside(t_map *map)
{
	int	y;
	int	x;

	y = 0;
	while (map->map[y])
	{
		x = 0;
		while (map->map[y][x])
		{
			if (!ft_isspace(map->map[y][x]))
				if (check_spaces_utils(map, y, x))
					return (1);
			x++;
		}
		y++;
	}
	return (0);
}

int	check_map_input(t_map *map)
{
	int	y;
	int	x;

	y = 0;
	map->player_dir = 'A';
	while (map->map[y])
	{
		x = 0;
		while (map->map[y][x])
		{
			while (!ft_isspace(map->map[y][x]))
				x++;
			if (!ft_strchr("NESWAD10", map->map[y][x]))
				return (msg("Invalid map: wrong character found.\n", "", 1));
			if (ft_strchr("NESW", map->map[y][x]) && map->player_dir != 'A')
				return (msg("Invalid map: multiple players found.\n", "", 1));
			if (ft_strchr("NESW", map->map[y][x]) && map->player_dir == 'A')
				map->player_dir = map->map[y][x];
			x++;
		}
		y++;
	}
	return (0);
}

int	check_player_pos(t_map *map, t_player *player)
{
	int	y;
	int	x;
	int	count;

	count = 0;
	y = 0;
	while (map->map[y])
	{
		x = 0;
		while (map->map[y][x])
		{
			if (ft_strchr("NESW", map->map[y][x]))
			{
				player->x = x * 64 + 32;
				player->y = y * 64 + 32;
				count = 1;
			}
			x++;
		}
		y++;
	}
	if (count == 0)
		return (msg("No players found.", "\n", 1));
	return (0);
}

int	verif_read_map(char **line, t_assets *assets, int fd, t_map *map)
{
	if (!map->map)
		return (close(fd), 1);
	if (skip_assets(line, assets, fd, map))
		return (free(line), 1);
	return (0);
}
