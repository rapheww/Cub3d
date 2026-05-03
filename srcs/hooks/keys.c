/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 21:48:30 by lchambos          #+#    #+#             */
/*   Updated: 2026/04/20 18:54:17 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	key_press(int keycode, t_game *game)
{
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
