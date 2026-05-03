/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stuff_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/20 20:44:14 by rchaumei          #+#    #+#             */
/*   Updated: 2026/04/22 23:21:02 by lchambos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	put_pixel(int x, int y, int color, t_game *game)
{
	int	index;

	if (x >= WIDTH || y >= HEIGHT || x < 0 || y < 0)
		return ;
	index = y * game->size_line + x * game->bpp / 8;
	game->data[index] = color & 0xFF;
	game->data[index + 1] = (color >> 8) & 0xFF;
	game->data[index + 2] = (color >> 16) & 0xFF;
}

void	clear_image(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			put_pixel(x, y, 0, game);
			x++;
		}
		y++;
	}
}

float	distance(float x, float y)
{
	return (sqrt(x * x + y * y));
}

int	get_rgb(char **rgb)
{
	int	r;
	int	g;
	int	b;

	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	return ((r << 16) | (g << 8) | b);
}

void	cam_move_right(t_game *game, double rot, double old_dir_x,
		double old_plane_x)
{
	double	rot_neg;

	if (game->player.key_right)
	{
		rot_neg = -rot;
		old_dir_x = game->player.dir_x;
		game->player.dir_x = game->player.dir_x * cos(rot_neg)
			- game->player.dir_y * sin(rot_neg);
		game->player.dir_y = old_dir_x * sin(rot_neg) + game->player.dir_y
			* cos(rot_neg);
		old_plane_x = game->player.plane_x;
		game->player.plane_x = game->player.plane_x * cos(rot_neg)
			- game->player.plane_y * sin(rot_neg);
		game->player.plane_y = old_plane_x * sin(rot_neg) + game->player.plane_y
			* cos(rot_neg);
	}
}
