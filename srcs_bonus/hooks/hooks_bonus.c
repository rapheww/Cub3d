/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 22:10:43 by lchambos          #+#    #+#             */
/*   Updated: 2026/04/30 16:23:01 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	close_window(t_game *game)
{
	destroy_images_full(game);
	if (game->start_img)
		mlx_destroy_image(game->mlx, game->start_img);
	if (game->menu.img)
		mlx_destroy_image(game->mlx, game->menu.img);
	destroy_anim(game);
	free_assets(game->assets);
	free_map(game->map->map);
	free_doors(game);
	mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	exit(0);
}

int	key_hook(int keycode, void *param)
{
	t_game	*g;

	g = (t_game *)param;
	if (keycode == KEY_ESC)
		close_window(g);
	return (0);
}

int	clean_exit(t_game *game, int flag)
{
	destroy_anim(game);
	if (game->start_img)
		mlx_destroy_image(game->mlx, game->start_img);
	if (game->menu.img)
		mlx_destroy_image(game->mlx, game->menu.img);
	free_assets(game->assets);
	free_map(game->map->map);
	if (flag == 0)
		mlx_destroy_image(game->mlx, game->img);
	if (flag == 1)
		destroy_images_full(game);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	return (1);
}
