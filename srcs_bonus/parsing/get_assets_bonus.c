/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_assets_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 16:24:35 by rchaumei          #+#    #+#             */
/*   Updated: 2026/05/02 16:30:57 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	check_rgb(char **tmp)
{
	int	i;
	int	y;
	int	value;

	i = 0;
	while (tmp[i])
	{
		y = 0;
		while (tmp[i][y])
		{
			if (!ft_isdigit(tmp[i][y]))
				return (1);
			y++;
		}
		if (y > 3)
			return (1);
		value = ft_atoi(tmp[i]);
		if (value < 0 || value > 255)
			return (1);
		i++;
	}
	if (i > 3)
		return (1);
	return (0);
}

static int	get_floor(t_assets *assets, char *line, char *tmp, char **tmp_split)
{
	int		i;
	char	*tmp_space;
	char	**tmp_fc;

	line += 2;
	i = 0;
	tmp_fc = ft_split(line, ',');
	while (tmp_fc[i])
	{
		tmp_space = tmp_fc[i];
		tmp_fc[i] = ft_strtrim(tmp_fc[i], "\t \n");
		free(tmp_space);
		i++;
	}
	if (check_rgb(tmp_fc))
		return (free_map(tmp_fc), free_map(tmp_split), free(tmp),
			close(assets->fd), 1);
	assets->floor = tmp_fc;
	return (0);
}

static int	get_ceiling(t_assets *assets, char *line, char *tmp,
		char **tmp_split)
{
	int		i;
	char	*tmp_space;
	char	**tmp_fc;

	line += 2;
	i = 0;
	tmp_fc = ft_split(line, ',');
	while (tmp_fc[i])
	{
		tmp_space = tmp_fc[i];
		tmp_fc[i] = ft_strtrim(tmp_fc[i], "\t \n");
		free(tmp_space);
		i++;
	}
	if (check_rgb(tmp_fc))
		return (free_map(tmp_fc), free_map(tmp_split), free(tmp),
			close(assets->fd), 1);
	assets->ceiling = tmp_fc;
	return (0);
}

int	get_assets(t_assets *assets, char *line, char *tmp, char **tmp_split)
{
	if (!ft_strncmp("NO ", line, 3) && !assets->no)
		assets->no = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("SO ", line, 3) && !assets->so)
		assets->so = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("WE ", line, 3) && !assets->we)
		assets->we = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("EA ", line, 3) && !assets->ea)
		assets->ea = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("D ", line, 2) && !assets->door.p)
		assets->door.p = ft_strtrim((line + 1), "\t \n");
	else if (!get_anim(assets, line))
		return (0);
	else
		return (free_map(tmp_split), free(tmp), close(assets->fd), 1);
	return (0);
}

int	get_fc(t_assets *assets, char *line, char *tmp, char **tmp_split)
{
	if (!ft_strncmp("F ", line, 2) && !assets->floor)
	{
		if (get_floor(assets, line, tmp, tmp_split))
			return (1);
	}
	else if (!ft_strncmp("C ", line, 2) && !assets->ceiling)
	{
		if (get_ceiling(assets, line, tmp, tmp_split))
			return (1);
	}
	else
		return (free_map(tmp_split), free(tmp), close(assets->fd), 1);
	return (0);
}
