/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 21:48:30 by lchambos          #+#    #+#             */
/*   Updated: 2026/04/30 16:30:30 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	interact_door(t_game *game, int x, int y)
{
	if (game->doors[y][x].opening == 0)
	{
		if (game->doors[y][x].open == 0.0)
			game->doors[y][x].opening = 1;
		else if (game->doors[y][x].open == 1.0)
			game->doors[y][x].opening = -1;
	}
	else
		game->doors[y][x].opening *= -1;
}

void	key_press2(int keycode, t_game *game)
{
	int	target_x;
	int	target_y;

	if (keycode == KEY_ESC)
		close_window(game);
	if (keycode == KEY_W)
		game->player.key_w = true;
	else if (keycode == KEY_A)
		game->player.key_a = true;
	else if (keycode == KEY_S)
		game->player.key_s = true;
	else if (keycode == KEY_D)
		game->player.key_d = true;
	else if (keycode == KEY_LEFT)
		game->player.key_left = true;
	else if (keycode == KEY_RIGHT)
		game->player.key_right = true;
	if (keycode == KEY_E)
	{
		target_x = (int)((game->player.x + game->player.dir_x * 96) / 64);
		target_y = (int)((game->player.y + game->player.dir_y * 96) / 64);
		if (game->map->map[target_y][target_x] == 'D')
			interact_door(game, target_x, target_y);
	}
}

int	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_ENTER)
		game->start = 1;
	if (keycode == KEY_TAB)
	{
		if (!game->start)
			return (0);
		if (game->menu.open == 0)
		{
			mlx_put_image_to_window(game->mlx, game->win, game->menu.img, 0, 0);
			game->menu.open = 1;
		}
		else if (game->menu.open == 1)
		{
			game->menu.open = 0;
			mlx_clear_window(game->mlx, game->win);
			move_player(game);
		}
	}
	key_press2(keycode, game);
	return (0);
}

int	key_release(int keycode, t_game *game)
{
	if (keycode == KEY_W)
		game->player.key_w = false;
	else if (keycode == KEY_A)
		game->player.key_a = false;
	else if (keycode == KEY_S)
		game->player.key_s = false;
	else if (keycode == KEY_D)
		game->player.key_d = false;
	else if (keycode == KEY_LEFT)
		game->player.key_left = false;
	else if (keycode == KEY_RIGHT)
		game->player.key_right = false;
	return (0);
}
