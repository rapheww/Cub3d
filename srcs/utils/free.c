/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 17:08:12 by rchaumei          #+#    #+#             */
/*   Updated: 2026/04/21 13:58:52 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	free_game(t_game *game)
{
	int	i;

	if (!game->map || !game->map->map)
		return ;
	i = 0;
	while (game->map->map[i])
	{
		free(game->map->map[i]);
		i++;
	}
	free(game->map->map);
	game->map->map = NULL;
}

void	free_map(char **map)
{
	int	i;

	i = 0;
	if (!map)
		return ;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

void	free_assets(t_assets assets)
{
	if (assets.ceiling)
		free_map(assets.ceiling);
	if (assets.floor)
		free_map(assets.floor);
	if (assets.no)
		free(assets.no);
	if (assets.so)
		free(assets.so);
	if (assets.ea)
		free(assets.ea);
	if (assets.we)
		free(assets.we);
}

void	destroy_images_full(t_game *game)
{
	if (game->assets.ea_wall.img)
		mlx_destroy_image(game->mlx, game->assets.ea_wall.img);
	if (game->assets.we_wall.img)
		mlx_destroy_image(game->mlx, game->assets.we_wall.img);
	if (game->assets.no_wall.img)
		mlx_destroy_image(game->mlx, game->assets.no_wall.img);
	if (game->assets.so_wall.img)
		mlx_destroy_image(game->mlx, game->assets.so_wall.img);
	mlx_destroy_image(game->mlx, game->img);
}

void	destroy_images(t_game *game)
{
	if (game->assets.ea_wall.img)
		mlx_destroy_image(game->mlx, game->assets.ea_wall.img);
	if (game->assets.we_wall.img)
		mlx_destroy_image(game->mlx, game->assets.we_wall.img);
	if (game->assets.no_wall.img)
		mlx_destroy_image(game->mlx, game->assets.no_wall.img);
	if (game->assets.so_wall.img)
		mlx_destroy_image(game->mlx, game->assets.so_wall.img);
}
