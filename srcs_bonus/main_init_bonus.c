/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_init_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/30 16:34:53 by rchaumei          #+#    #+#             */
/*   Updated: 2026/05/02 19:38:08 by lchambos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	init_window(t_game *game)
{
	game->win = mlx_new_window(game->mlx, WIDTH, HEIGHT, "cub3d");
	game->img = mlx_new_image(game->mlx, WIDTH, HEIGHT);
	game->data = mlx_get_data_addr(game->img, &game->bpp, &game->size_line,
			&game->endian);
	game->start = 0;
	game->mouse_last = 0;
	game->start_img = mlx_xpm_file_to_image(game->mlx,
			"./sprites/start_menu.xpm", &game->s_width, &game->s_height);
	if (!game->start_img)
		return (1);
	return (0);
}

int	init_menu(t_game *game)
{
	game->menu.open = 0;
	game->menu.img = mlx_xpm_file_to_image(game->mlx, "./sprites/menu.xpm",
			&game->menu.width, &game->menu.height);
	if (!game->menu.img)
		return (1);
	return (0);
}

int	starting(t_game *game)
{
	if (init_game(game->map, game))
		return (free_assets(game->assets), free_map(game->map->map),
			mlx_destroy_display(game->mlx), free(game->mlx), 1);
	if (init_window(game))
		return (clean_exit(game, 1));
	mlx_mouse_move(game->mlx, game->win, WIDTH / 2, HEIGHT / 2);
	mlx_put_image_to_window(game->mlx, game->win, game->start_img, 0, 0);
	if (init_menu(game))
		return (clean_exit(game, 1));
	return (0);
}
