/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 16:50:14 by rchaumei          #+#    #+#             */
/*   Updated: 2026/04/30 17:54:57 by lchambos         ###   ########.fr       */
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

static void	check_w_s(t_game *game, float speed)
{
	if (game->player.key_w)
	{
		if (game->player.x + game->cos_angle * speed <= 0 || game->player.x
			+ game->cos_angle * speed >= game->map->width * 64)
			return ;
		if (game->player.y + game->sin_angle * speed <= 0 || game->player.y
			+ game->sin_angle * speed >= game->map->height * 64)
			return ;
		game->player.x += game->cos_angle * speed;
		game->player.y += game->sin_angle * speed;
	}
	if (game->player.key_s)
	{
		if (game->player.x - game->cos_angle * speed <= 0 || game->player.x
			- game->cos_angle * speed >= game->map->width * 64)
			return ;
		if (game->player.y - game->sin_angle * speed <= 0 || game->player.y
			- game->sin_angle * speed >= game->map->height * 64)
			return ;
		game->player.x -= game->cos_angle * speed;
		game->player.y -= game->sin_angle * speed;
	}
}

void	move_with_angle(t_game *game, float speed)
{
	game->cos_angle = game->player.dir_x;
	game->sin_angle = game->player.dir_y;
	check_w_s(game, speed);
	if (game->player.key_a)
	{
		if (game->player.x + game->sin_angle * speed <= 0 || game->player.x
			+ game->sin_angle * speed >= game->map->width * 64)
			return ;
		if (game->player.y - game->cos_angle * speed <= 0 || game->player.y
			- game->cos_angle * speed >= game->map->height * 64)
			return ;
		game->player.x += game->sin_angle * speed;
		game->player.y -= game->cos_angle * speed;
	}
	if (game->player.key_d)
	{
		if (game->player.x - game->sin_angle * speed <= 0 || game->player.x
			- game->sin_angle * speed >= game->map->width * 64)
			return ;
		if (game->player.y + game->cos_angle * speed <= 0 || game->player.y
			+ game->cos_angle * speed >= game->map->height * 64)
			return ;
		game->player.x -= game->sin_angle * speed;
		game->player.y += game->cos_angle * speed;
	}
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
	init_step(game, r);
	perform_dda(game, r);
}

int	move_player(t_game *game)
{
	float	speed;
	int		x;
	t_ray	r;
	t_draw	d;

	speed = 3;
	move_cam_angle(game);
	move_with_angle(game, speed);
	clear_image(game);
	x = 0;
	while (x < WIDTH)
	{
		init_move_player(game, &r, x);
		if (r.side == 0)
			r.perp_wall_dist = r.side_dist_x - r.delta_dist_x;
		else
			r.perp_wall_dist = r.side_dist_y - r.delta_dist_y;
		game->tex = get_texture(game, &r);
		prepare_draw(game, &r, &d, game->tex);
		draw_column(game, x, &r, &d);
		x++;
	}
	mlx_put_image_to_window(game->mlx, game->win, game->img, 0, 0);
	return (0);
}
