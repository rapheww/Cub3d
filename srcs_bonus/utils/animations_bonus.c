/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animations_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:01:22 by lchambos          #+#    #+#             */
/*   Updated: 2026/05/02 16:26:08 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static double	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec + tv.tv_usec / 1000000.0);
}

static int	helper_anim(t_game *game)
{
	int	fail;

	fail = 0;
	if (load_texture(game->mlx, game->assets.anim[5].p, &game->assets.anim[5]))
		fail = 1;
	if (load_texture(game->mlx, game->assets.anim[6].p, &game->assets.anim[6]))
		fail = 1;
	if (load_texture(game->mlx, game->assets.anim[7].p, &game->assets.anim[7]))
		fail = 1;
	if (load_texture(game->mlx, game->assets.anim[8].p, &game->assets.anim[8]))
		fail = 1;
	if (load_texture(game->mlx, game->assets.anim[9].p, &game->assets.anim[9]))
		fail = 1;
	if (load_texture(game->mlx, game->assets.anim[10].p,
			&game->assets.anim[10]))
		fail = 1;
	if (load_texture(game->mlx, game->assets.anim[11].p,
			&game->assets.anim[11]))
		fail = 1;
	if (fail == 1)
		return (1);
	return (0);
}

int	load_anim(t_game *game, t_anim *a)
{
	int	fail;

	fail = 0;
	if (load_texture(game->mlx, game->assets.anim[0].p, &game->assets.anim[0]))
		fail = 1;
	if (load_texture(game->mlx, game->assets.anim[1].p, &game->assets.anim[1]))
		fail = 1;
	if (load_texture(game->mlx, game->assets.anim[2].p, &game->assets.anim[2]))
		fail = 1;
	if (load_texture(game->mlx, game->assets.anim[3].p, &game->assets.anim[3]))
		fail = 1;
	if (load_texture(game->mlx, game->assets.anim[4].p, &game->assets.anim[4]))
		fail = 1;
	if (helper_anim(game) || fail == 1)
		return (msg("Wrong image path", "\n", 1));
	a->frame = 0;
	a->speed = 0.25;
	a->last_time = 0;
	a->timer = 0;
	return (0);
}

void	animate(t_anim *anim)
{
	double	current;
	double	delta;

	current = get_time();
	delta = current - anim->last_time;
	anim->last_time = current;
	anim->timer += delta;
	if (anim->timer >= anim->speed)
	{
		anim->frame = (anim->frame + 1) % 12;
		anim->timer = 0;
	}
}

void	all_hook(t_game *game)
{
	mlx_hook(game->win, 17, 0, (void *)close_window, game);
	mlx_hook(game->win, 2, 1L << 0, (void *)key_press, game);
	mlx_hook(game->win, 3, 1L << 1, (void *)key_release, game);
	mlx_hook(game->win, 6, 1L << 6, (void *)move_mouse, game);
	mlx_loop_hook(game->mlx, (void *)move_player, game);
}
