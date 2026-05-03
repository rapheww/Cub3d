/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   make_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 18:08:38 by lchambos          #+#    #+#             */
/*   Updated: 2026/04/21 18:05:36 by lchambos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	check_line_content(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (ft_isspace(line[i]))
			return (1);
		i++;
	}
	return (0);
}

int	skip_assets(char **line, t_assets *assets, int fd, t_map *map)
{
	int	i;

	i = 0;
	*line = get_next_line(fd);
	if (!(*line))
	{
		if (map->map)
			free(map->map);
		return (close(fd), 1);
	}
	while (*line && i < assets->map_start)
	{
		i++;
		free(*line);
		*line = get_next_line(fd);
	}
	return (0);
}

void	define_map_size(t_map *map, char *file, t_assets *assets)
{
	char	*line;
	int		fd;

	fd = open(file, O_RDONLY);
	map->width = 0;
	map->height = 0;
	if (skip_assets(&line, assets, fd, map))
	{
		free(line);
		return ;
	}
	while (line)
	{
		if (check_line_content(line))
		{
			if (map->width < ft_strlen(line))
				map->width = ft_strlen(line) - 1;
			map->height++;
		}
		free(line);
		line = get_next_line(fd);
	}
	free_gnl(fd);
	close(fd);
}

void	map_pad_utils(int x, int y, char **map, char **new)
{
	if (x - 1 < ft_strlen(map[y - 1]) && map[y - 1][x - 1] != ' ')
		new[y][x] = map[y - 1][x - 1];
	else
		new[y][x] = 'X';
}

char	**read_map(char *file, t_map *map, t_assets *assets)
{
	int		fd;
	char	*line;
	int		i;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (NULL);
	map->map = malloc(sizeof(char *) * (map->height + 1));
	if (verif_read_map(&line, assets, fd, map))
		return (NULL);
	i = 0;
	while (line)
	{
		if (check_line_content(line))
		{
			if (line[ft_strlen(line) - 1] == '\n')
				line[ft_strlen(line) - 1] = '\0';
			map->map[i++] = line;
		}
		else
			free(line);
		line = get_next_line(fd);
	}
	map->map[i] = NULL;
	return (free(line), close(fd), map->map);
}
