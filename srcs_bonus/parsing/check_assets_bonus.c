/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_assets_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 17:36:03 by rchaumei          #+#    #+#             */
/*   Updated: 2026/05/03 12:51:47 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	empty_assets(t_assets *assets)
{
	int	i;

	if (!assets->ea)
		return (1);
	if (!assets->we)
		return (1);
	if (!assets->so)
		return (1);
	if (!assets->no)
		return (1);
	if (!assets->ceiling)
		return (1);
	if (!assets->ceiling[0] || !assets->ceiling[1] || !assets->ceiling[2])
		return (1);
	if (!assets->floor)
		return (1);
	if (!assets->floor[0] || !assets->floor[1] || !assets->floor[2])
		return (1);
	if (!assets->door.p)
		return (1);
	i = 0;
	while (i < 12)
	{
		if (!assets->anim[i].p)
			return (1);
		i++;
	}
	return (0);
}

static int	init_assets(t_assets *assets, int *i, char *filename, int *fd)
{
	int	j;

	assets->map_start = 0;
	assets->no = NULL;
	assets->so = NULL;
	assets->we = NULL;
	assets->ea = NULL;
	assets->ceiling = NULL;
	assets->floor = NULL;
	assets->door.p = NULL;
	j = 0;
	while (j < 12)
	{
		assets->anim[j].p = NULL;
		j++;
	}
	*i = 0;
	*fd = open(filename, O_RDONLY);
	if (*fd < 0)
		return (1);
	return (0);
}

static int	check_assets(char *line, t_assets *assets, int fd, char *tmp)
{
	char	**tmp_split;

	tmp_split = ft_split(line, ' ');
	assets->fd = fd;
	if (tmp_split[0] && tmp_split[1] && !tmp_split[2] && tmp_split[1]
		&& tmp_split[0][0] != 'F' && tmp_split[0][0] != 'C')
	{
		if (get_assets(assets, line, tmp, tmp_split))
			return (1);
	}
	else
	{
		if (get_fc(assets, line, tmp, tmp_split))
			return (1);
	}
	return (free_map(tmp_split), 0);
}

int	define_assets(char *filename, t_assets *assets)
{
	char	*line;
	int		i;
	char	*tmp;
	int		fd;

	if (init_assets(assets, &i, filename, &fd))
		return (1);
	line = get_next_line(fd);
	while (line && empty_assets(assets))
	{
		tmp = line;
		while (*line && !ft_isspace(*line))
			line++;
		if (line && *line)
			if (check_assets(line, assets, fd, tmp))
				return (free_gnl(fd), 1);
		assets->map_start++;
		free(tmp);
		line = get_next_line(fd);
		if (!line)
			break ;
	}
	if (empty_assets(assets))
		return (free(line), close(fd), 1);
	return (free(line), close(fd), 0);
}

int	check_map_name(char *str)
{
	char	*filename;
	int		len;
	int		fd;

	if (!str)
		return (1);
	filename = ft_strrchr(str, '/');
	if (filename)
		filename++;
	if (!filename)
		filename = str;
	len = ft_strlen(filename);
	if (len <= 4)
		return (1);
	if (ft_strcmp((filename + len - 4), ".cub"))
		return (1);
	fd = open(str, O_RDONLY);
	if (fd == -1)
		return (1);
	close(fd);
	return (0);
}
