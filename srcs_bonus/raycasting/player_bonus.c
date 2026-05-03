/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 16:50:14 by rchaumei          #+#    #+#             */
/*   Updated: 2026/04/30 16:27:36 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static void	move_cam_angle(t_game *game)
{
	double	rot;
	double	old_dir_x;
	double	old_plane_x;

	rot = 0.025;
	old_dir_x = 0;
	old_plane_x = 0;
	if (game->player.key_left)
	{
		old_dir_x = game->player.dir_x;
		game->player.dir_x = game->player.dir_x * cos(rot) - game->player.dir_y
			* sin(rot);
		game->player.dir_y = old_dir_x * sin(rot) + game->player.dir_y
			* cos(rot);
		old_plane_x = game->player.plane_x;
		game->player.plane_x = game->player.plane_x * cos(rot)
			- game->player.plane_y * sin(rot);
		game->player.plane_y = old_plane_x * sin(rot) + game->player.plane_y
			* cos(rot);
	}
	cam_move_right(game, rot, old_dir_x, old_plane_x);
}

static void	init_move_player(t_game *game, t_ray *r, int x)
{
	double	camera_x;

	camera_x = 2 * x / (double)WIDTH - 1;
	r->ray_dir_x = game->player.dir_x + game->player.plane_x * camera_x;
	r->map_x = (int)(game->player.x / 64);
	r->ray_dir_y = game->player.dir_y + game->player.plane_y * camera_x;
	r->map_y = (int)(game->player.y / 64);
	r->delta_dist_x = fabs(64 / r->ray_dir_x);
	r->delta_dist_y = fabs(64 / r->ray_dir_y);
}

int	start_game(t_game *game)
{
	if (game->menu.open)
		return (1);
	if (!game->start)
		return (1);
	animate(&game->anim);
	move_cam_angle(game);
	return (0);
}

int	move_player(t_game *game)
{
	float	speed;
	int		x;
	t_ray	r;
	t_draw	d;

	speed = 3;
	if (start_game(game))
		return (0);
	move_with_angle(game, speed);
	clear_image(game);
	x = 0;
	while (x < WIDTH)
	{
		init_move_player(game, &r, x);
		init_step(game, &r);
		perform_dda(game, &r);
		game->tex = get_texture(game, &r);
		prepare_draw(game, &r, &d, game->tex);
		draw_column(game, x, &r, &d);
		x++;
	}
	update_doors(game);
	draw_map(game->map, game);
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
	return (0);
}
