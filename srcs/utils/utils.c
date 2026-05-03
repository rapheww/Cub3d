/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 21:55:17 by lchambos          #+#    #+#             */
/*   Updated: 2026/04/21 17:11:16 by lchambos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	msg(char *str1, char *str2, int erno)
{
	char	*test;

	test = ft_strjoin(str1, str2);
	if (!test)
		return (0);
	write(2, test, ft_strlen(test));
	free(test);
	return (erno);
}

int	load_texture(void *mlx, char *path, t_texture *tex)
{
	tex->img = mlx_xpm_file_to_image(mlx, path, &tex->width, &tex->height);
	if (!tex->img)
		return (1);
	tex->data = mlx_get_data_addr(tex->img, &tex->bpp, &tex->size_line,
			&tex->endian);
	if (!tex->data)
		return (1);
	return (0);
}
