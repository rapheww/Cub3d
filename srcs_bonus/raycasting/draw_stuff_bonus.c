/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_stuff_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 21:51:24 by lchambos          #+#    #+#             */
/*   Updated: 2026/04/30 12:26:28 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	init_step(t_game *g, t_ray *r)
{
	if (r->ray_dir_x < 0)
	{
		r->step_x = -1;
		r->side_dist_x = (g->player.x - r->map_x * 64) * r->delta_dist_x / 64;
	}
	else
	{
		r->step_x = 1;
		r->side_dist_x = ((r->map_x + 1) * 64 - g->player.x) * r->delta_dist_x
			/ 64;
	}
	if (r->ray_dir_y < 0)
	{
		r->step_y = -1;
		r->side_dist_y = (g->player.y - r->map_y * 64) * r->delta_dist_y / 64;
	}
	else
	{
		r->step_y = 1;
		r->side_dist_y = ((r->map_y + 1) * 64 - g->player.y) * r->delta_dist_y
			/ 64;
	}
}

static int	helper_dda(t_game *g, double hit_pos, t_ray *r, double *perp_dist)
{
	if (g->map->map[r->map_y][r->map_x] == '1'
		|| g->map->map[r->map_y][r->map_x] == 'A')
		return (1);
	if (g->map->map[r->map_y][r->map_x] == 'D')
	{
		if (r->side == 0)
			*perp_dist = r->side_dist_x - r->delta_dist_x;
		else
			*perp_dist = r->side_dist_y - r->delta_dist_y;
		if (r->side == 0)
			hit_pos = (g->player.y / 64.0) + *perp_dist / 64.0 * r->ray_dir_y;
		else
			hit_pos = (g->player.x / 64.0) + *perp_dist / 64.0 * r->ray_dir_x;
		hit_pos -= floor(hit_pos);
		if (hit_pos > g->doors[r->map_y][r->map_x].open)
			return (1);
	}
	return (0);
}

void	perform_dda(t_game *g, t_ray *r)
{
	double	hit_pos;
	int		hit;
	double	perp_dist;

	hit = 0;
	hit_pos = 0.0;
	while (!hit)
	{
		if (r->side_dist_x < r->side_dist_y)
		{
			r->side_dist_x += r->delta_dist_x;
			r->map_x += r->step_x;
			r->side = 0;
		}
		else
		{
			r->side_dist_y += r->delta_dist_y;
			r->map_y += r->step_y;
			r->side = 1;
		}
		if (r->map_x < 0 || r->map_x >= g->map->width || r->map_y < 0
			|| r->map_y >= g->map->height)
			break ;
		hit = helper_dda(g, hit_pos, r, &perp_dist);
	}
}

t_texture	get_texture(t_game *g, t_ray *r)
{
	if (g->map->map[r->map_y][r->map_x] == 'A')
		return (g->assets.anim[g->anim.frame]);
	if (g->map->map[r->map_y][r->map_x] == 'D')
		return (g->assets.door);
	if (r->side == 0)
	{
		if (r->ray_dir_x > 0)
			return (g->assets.ea_wall);
		return (g->assets.we_wall);
	}
	if (r->ray_dir_y > 0)
		return (g->assets.so_wall);
	return (g->assets.no_wall);
}

void	draw_column(t_game *g, int x, t_ray *r, t_draw *d)
{
	int	y;
	int	color;
	int	index;
	int	tex_y;

	d->step = (double)g->tex.height / d->line_height;
	d->tex_pos = (d->draw_start - HEIGHT / 2 + d->line_height / 2) * d->step;
	color = get_rgb(g->assets.ceiling);
	y = 0;
	while (y < d->draw_start)
		put_pixel(x, y++, color, g);
	if (r->side == 1)
		color = 0xAAAAAA;
	while (y < d->draw_end)
	{
		tex_y = (int)d->tex_pos % g->tex.height;
		d->tex_pos += d->step;
		index = tex_y * g->tex.size_line + d->tex_x * (g->tex.bpp / 8);
		color = *(unsigned int *)(g->tex.data + index);
		put_pixel(x, y++, color, g);
	}
	color = get_rgb(g->assets.floor);
	while (y < HEIGHT)
		put_pixel(x, y++, color, g);
}
