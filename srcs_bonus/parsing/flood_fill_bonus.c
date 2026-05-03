/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/18 13:19:29 by lchambos          #+#    #+#             */
/*   Updated: 2026/04/30 15:47:58 by lchambos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static char	**alloc_padded_map(int h, int w)
{
	char	**new;
	int		y;

	new = malloc(sizeof(char *) * (h + 3));
	if (!new)
		return (NULL);
	y = 0;
	while (y < h + 2)
	{
		new[y] = malloc(sizeof(char) * (w + 3));
		if (!new[y])
			return (NULL);
		y++;
	}
	new[h + 2] = NULL;
	return (new);
}

static char	**pad_map(char **map, int h, int w)
{
	char	**new;
	int		y;
	int		x;

	new = alloc_padded_map(h, w);
	if (!new)
		return (NULL);
	y = 0;
	while (y < h + 2)
	{
		x = 0;
		while (x < w + 2)
		{
			if (y <= 0 || x <= 0 || y >= h + 1 || x >= w + 1)
				new[y][x] = 'X';
			else
				map_pad_utils(x, y, map, new);
			x++;
		}
		new[y][w + 2] = '\0';
		y++;
	}
	return (new);
}

static void	flood_fill(char **map, int x, int y)
{
	if (y < 0 || !map[y] || x < 0 || x >= ft_strlen(map[y]))
		return ;
	if (ft_strchr("NSEWD0", map[y][x]))
		map[y][x] = 'L';
	if (map[y][x] == '1' || map[y][x] == '-' || map[y][x] == 'L'
		|| map[y][x] == 'A')
		return ;
	map[y][x] = '-';
	flood_fill(map, x + 1, y);
	flood_fill(map, x - 1, y);
	flood_fill(map, x, y + 1);
	flood_fill(map, x, y - 1);
}

static int	check_flood(char **map)
{
	int	x;
	int	y;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'L')
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}

int	validate_map(t_map *map)
{
	char	**map_copy;

	map_copy = pad_map(map->map, map->height, map->width);
	if (!map_copy)
		return (msg("Malloc failed", "", 1));
	flood_fill(map_copy, 0, 0);
	if (!check_flood(map_copy))
	{
		free_map(map_copy);
		return (msg("Invalid map:", " not fully enclosed.", 1));
	}
	free_map(map_copy);
	return (0);
}
