/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   asssets_anim_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/02 16:29:11 by rchaumei          #+#    #+#             */
/*   Updated: 2026/05/02 16:30:51 by rchaumei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	get_anim2(t_assets *assets, char *line)
{
	if (!ft_strncmp("A7 ", line, 3) && !assets->anim[6].p)
		assets->anim[6].p = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("A8 ", line, 3) && !assets->anim[7].p)
		assets->anim[7].p = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("A9 ", line, 3) && !assets->anim[8].p)
		assets->anim[8].p = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("A10 ", line, 4) && !assets->anim[9].p)
		assets->anim[9].p = ft_strtrim((line + 3), "\t \n");
	else if (!ft_strncmp("A11 ", line, 4) && !assets->anim[10].p)
		assets->anim[10].p = ft_strtrim((line + 3), "\t \n");
	else if (!ft_strncmp("A12 ", line, 4) && !assets->anim[11].p)
		assets->anim[11].p = ft_strtrim((line + 3), "\t \n");
	else
		return (1);
	return (0);
}

int	get_anim(t_assets *assets, char *line)
{
	if (!ft_strncmp("A1 ", line, 3) && !assets->anim[0].p)
		assets->anim[0].p = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("A2 ", line, 3) && !assets->anim[1].p)
		assets->anim[1].p = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("A3 ", line, 3) && !assets->anim[2].p)
		assets->anim[2].p = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("A4 ", line, 3) && !assets->anim[3].p)
		assets->anim[3].p = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("A5 ", line, 3) && !assets->anim[4].p)
		assets->anim[4].p = ft_strtrim((line + 2), "\t \n");
	else if (!ft_strncmp("A6 ", line, 3) && !assets->anim[5].p)
		assets->anim[5].p = ft_strtrim((line + 2), "\t \n");
	else if (get_anim2(assets, line) == 0)
		return (0);
	else
		return (1);
	return (0);
}
