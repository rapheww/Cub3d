/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_stuff.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 21:51:24 by lchambos          #+#    #+#             */
/*   Updated: 2026/04/29 12:28:11 by lchambos         ###   ########.fr       */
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

void	perform_dda(t_game *g, t_ray *r)
{
	int	hit;

	hit = 0;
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
		if (g->map->map[r->map_y][r->map_x] == '1')
			hit = 1;
	}
}

t_texture	get_texture(t_game *g, t_ray *r)
{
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

void	prepare_draw(t_game *g, t_ray *r, t_draw *d, t_texture tex)
{
	if (r->side == 0)
		d->wall_x = (g->player.y / 64.0) + r->perp_wall_dist / 64.0
			* r->ray_dir_y;
	else
		d->wall_x = (g->player.x / 64.0) + r->perp_wall_dist / 64.0
			* r->ray_dir_x;
	d->wall_x -= floor(d->wall_x);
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

void	draw_column(t_game *g, int x, t_ray *r, t_draw *d)
{
	int	y;
	int	color;
	int	tex_y;
	int	index;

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
		tex_y = (int)d->tex_pos & (g->tex.height - 1);
		d->tex_pos += d->step;
		index = tex_y * g->tex.size_line + d->tex_x * (g->tex.bpp / 8);
		color = *(unsigned int *)(g->tex.data + index);
		put_pixel(x, y++, color, g);
	}
	color = get_rgb(g->assets.floor);
	while (y < HEIGHT)
		put_pixel(x, y++, color, g);
}
