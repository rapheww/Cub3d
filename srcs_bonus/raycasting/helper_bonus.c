/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/30 15:01:32 by lchambos          #+#    #+#             */
/*   Updated: 2026/04/30 15:48:38 by lchambos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	prepare_draw(t_game *g, t_ray *r, t_draw *d, t_texture tex)
{
	if (r->side == 0)
		r->perp_wall_dist = r->side_dist_x - r->delta_dist_x;
	else
		r->perp_wall_dist = r->side_dist_y - r->delta_dist_y;
	if (r->side == 0)
		d->wall_x = (g->player.y / 64.0) + r->perp_wall_dist / 64.0
			* r->ray_dir_y;
	else
		d->wall_x = (g->player.x / 64.0) + r->perp_wall_dist / 64.0
			* r->ray_dir_x;
	d->wall_x -= floor(d->wall_x);
	if (g->map->map[r->map_y][r->map_x] == 'D')
		d->wall_x -= g->doors[r->map_y][r->map_x].open;
	d->tex_x = (int)(d->wall_x * tex.width);
	if (r->side == 0 && r->ray_dir_x > 0)
		d->tex_x = tex.width - d->tex_x - 1;
	if (r->side == 1 && r->ray_dir_y < 0)
		d->tex_x = tex.width - d->tex_x - 1;
	d->line_height = (int)(HEIGHT / r->perp_wall_dist * 64);
	d->draw_start = -d->line_height / 2 + HEIGHT / 2;
	d->draw_end = d->line_height / 2 + HEIGHT / 2;
	if (d->draw_start < 0)
		d->draw_start = 0;
	if (d->draw_end >= HEIGHT)
		d->draw_end = HEIGHT - 1;
}

static void	check_open(t_game *game, int x, int y)
{
	if (game->doors[y][x].opening == 1)
	{
		game->doors[y][x].open += 0.05;
		if (game->doors[y][x].open >= 1.0)
		{
			game->doors[y][x].open = 1.0;
			game->doors[y][x].opening = 0;
		}
	}
	else if (game->doors[y][x].opening == -1)
	{
		game->doors[y][x].open -= 0.05;
		if (game->doors[y][x].open <= 0.0)
		{
			game->doors[y][x].open = 0.0;
			game->doors[y][x].opening = 0;
		}
	}
}

void	update_doors(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map->height)
	{
		x = 0;
		while (x < game->map->width)
		{
			check_open(game, x, y);
			x++;
		}
		y++;
	}
}

void	destroy_anim(t_game *game)
{
	int	i;

	i = 0;
	while (i < 12)
	{
		if (game->assets.anim[i].img)
		{
			mlx_destroy_image(game->mlx, game->assets.anim[i].img);
			game->assets.anim[i].img = NULL;
		}
		i++;
	}
}
