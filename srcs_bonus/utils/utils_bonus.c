/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 21:55:17 by lchambos          #+#    #+#             */
/*   Updated: 2026/05/02 15:21:19 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	msg(char *str1, char *str2, int erno)
{
	char	*test;

	test = ft_strjoin(str1, str2);
	if (!test)
		return (0);
	write(2, test, ft_strlen(test));
	free(test);
	return (erno);
}

int	load_texture(void *mlx, char *path, t_texture *tex)
{
	tex->img = mlx_xpm_file_to_image(mlx, path, &tex->width, &tex->height);
	if (!tex->img)
		return (1);
	tex->data = mlx_get_data_addr(tex->img, &tex->bpp, &tex->size_line,
			&tex->endian);
	if (!tex->data)
		return (1);
	return (0);
}

void	free_doors(t_game *game)
{
	int	y;

	if (!game || !game->doors)
		return ;
	y = 0;
	while (y < game->map->height)
	{
		free(game->doors[y]);
		y++;
	}
	free(game->doors);
	game->doors = NULL;
}

int	init_doors(t_game *game)
{
	int	y;
	int	x;

	game->doors = malloc(sizeof(t_door *) * game->map->height);
	if (!game->doors)
		return (1);
	y = 0;
	while (y < game->map->height)
	{
		game->doors[y] = malloc(sizeof(t_door) * game->map->width);
		if (!game->doors[y])
			return (1);
		x = 0;
		while (x < game->map->width)
		{
			game->doors[y][x].open = 0.0;
			game->doors[y][x].opening = 0;
			game->doors[y][x].x = x;
			game->doors[y][x].y = y;
			x++;
		}
		y++;
	}
	return (0);
}

void	move_mouse(int x, int y, t_game *game)
{
	double	rot;
	double	old_dir_x;
	double	old_plane_x;
	double	delta;

	if (!game->mouse_last)
		delta = game->mouse_last - WIDTH / 2;
	else
		delta = x - WIDTH / 2;
	rot = delta * 0.00003;
	(void)y;
	old_dir_x = 0;
	old_plane_x = 0;
	old_dir_x = game->player.dir_x;
	game->player.dir_x = game->player.dir_x * cos(rot) - game->player.dir_y
		* sin(rot);
	game->player.dir_y = old_dir_x * sin(rot) + game->player.dir_y * cos(rot);
	old_plane_x = game->player.plane_x;
	game->player.plane_x = game->player.plane_x * cos(rot)
		- game->player.plane_y * sin(rot);
	game->player.plane_y = old_plane_x * sin(rot) + game->player.plane_y
		* cos(rot);
	game->mouse_last = x;
}
