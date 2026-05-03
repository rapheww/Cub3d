/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 17:13:23 by lchambos          #+#    #+#             */
/*   Updated: 2026/05/02 19:14:48 by lchambos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	full_check_map(t_map *map, char *map_path, t_assets *assets)
{
	if (check_map_name(map_path))
		return (msg("Invalid map name\n", "", 3));
	if (define_assets(map_path, assets))
		return (free_assets(*assets), msg("Invalid assets content\n", "", 2));
	define_map_size(map, map_path, assets);
	read_map(map_path, map, assets);
	if (check_map_input(map))
		return (free_assets(*assets), free_map(map->map), 1);
	if (check_spaces_inside(map))
		return (free_assets(*assets), free_map(map->map), 1);
	if (validate_map(map))
		return (free_assets(*assets), free_map(map->map), 1);
	return (0);
}

int	init_game(t_map *map, t_game *game)
{
	if (check_player_pos(map, &game->player))
		return (1);
	game->player.key_a = false;
	game->player.key_s = false;
	game->player.key_d = false;
	game->player.key_w = false;
	game->doors = NULL;
	if (map->player_dir == 'N')
		game->player.angle = 3 * PI / 2;
	else if (map->player_dir == 'S')
		game->player.angle = PI / 2;
	else if (map->player_dir == 'E')
		game->player.angle = 0;
	else if (map->player_dir == 'W')
		game->player.angle = PI;
	game->player.dir_x = cos(game->player.angle);
	game->player.dir_y = sin(game->player.angle);
	return (0);
}

static int	init_player(t_game *game)
{
	int		fail;
	double	fov;

	fail = 0;
	fov = 0.66;
	game->player.plane_x = -game->player.dir_y * fov;
	game->player.plane_y = game->player.dir_x * fov;
	game->player.key_left = false;
	game->player.key_right = false;
	if (load_texture(game->mlx, game->assets.no, &game->assets.no_wall) == 1)
		fail = 1;
	if (load_texture(game->mlx, game->assets.so, &game->assets.so_wall) == 1)
		fail = 1;
	if (load_texture(game->mlx, game->assets.ea, &game->assets.ea_wall) == 1)
		fail = 1;
	if (load_texture(game->mlx, game->assets.we, &game->assets.we_wall) == 1)
		fail = 1;
	if (load_texture(game->mlx, game->assets.door.p,
			&game->assets.door) == 1)
		fail = 1;
	if (fail == 1)
		return (msg("Wrong map path", "\n", 1));
	if (init_doors(game))
		return (msg("Malloc failed.", "\n", 1));
	return (0);
}

int	main(int ac, char **av)
{
	t_map		map;
	char		*map_path;
	t_assets	assets;
	t_game		game;

	if (ac != 2)
		return (msg("Wrong", " args loser\n", 1));
	map_path = av[1];
	if (full_check_map(&map, map_path, &assets))
		return (1);
	game.map = &map;
	game.assets = assets;
	game.mlx = mlx_init();
	if (!game.mlx)
		return (free_assets(assets), free_map(map.map), 1);
	if (starting(&game))
		return (1);
	if (load_anim(&game, &game.anim))
		return (clean_exit(&game, 0));
	if (init_player(&game))
		return (clean_exit(&game, 1));
	all_hook(&game);
	mlx_loop(game.mlx);
	return (0);
}
