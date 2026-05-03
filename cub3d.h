/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchambos <lchambos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 17:58:48 by lchambos          #+#    #+#             */
/*   Updated: 2026/05/02 19:14:11 by lchambos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "GNL/get_next_line.h"
# include "libft/libft.h"
# include "minilibx-linux/mlx.h"
# include <fcntl.h>
# include <math.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# define KEY_A 97
# define KEY_D 100
# define KEY_E 101
# define KEY_S 115
# define KEY_W 119
# define KEY_TAB 65289
# define KEY_ENTER 65293
# define KEY_RIGHT 65361
# define KEY_LEFT 65363
# define KEY_ESC 65307
# define WIDTH 1600
# define HEIGHT 1000
# define PI 3.1415

typedef struct s_map
{
	char		**map;
	int			width;
	int			height;
	char		player_dir;
}				t_map;

typedef struct s_anim
{
	void		*img[12];
	int			frame;
	double		timer;
	double		last_time;
	double		speed;
}				t_anim;

typedef struct s_texture
{
	char		*p;
	void		*img;
	char		*data;
	int			width;
	int			height;
	int			bpp;
	int			size_line;
	int			endian;
}				t_texture;

typedef struct s_assets
{
	char		*no;
	char		*so;
	char		*ea;
	char		*we;
	char		**floor;
	char		**ceiling;
	int			map_start;
	int			fd;
	t_texture	no_wall;
	t_texture	so_wall;
	t_texture	ea_wall;
	t_texture	we_wall;
	t_texture	door;
	t_texture	anim[12];
}				t_assets;

typedef struct s_ray
{
	double		ray_dir_x;
	double		ray_dir_y;
	int			map_x;
	int			map_y;
	double		delta_dist_x;
	double		delta_dist_y;
	double		side_dist_x;
	double		side_dist_y;
	int			step_x;
	int			step_y;
	int			side;
	double		perp_wall_dist;
	int			hit_door;
	int			door_x;
	int			door_y;
	double		door_dist;
}				t_ray;

typedef struct s_draw
{
	int			line_height;
	int			draw_start;
	int			draw_end;
	double		wall_x;
	int			tex_x;
	double		step;
	double		tex_pos;
}				t_draw;

typedef struct s_player
{
	float		x;
	float		y;
	float		angle;
	double		dir_x;
	double		dir_y;
	double		plane_x;
	double		plane_y;
	bool		key_w;
	bool		key_a;
	bool		key_s;
	bool		key_d;
	bool		key_right;
	bool		key_left;
}				t_player;

typedef struct s_door
{
	int			x;
	int			y;
	float		open;
	int			opening;
}				t_door;

typedef struct s_minimap
{
	int			x;
	int			y;
	int			pos_x;
	int			pos_y;
	int			range;
	float		player_x;
	float		player_y;
	int			map_x;
	int			map_y;
}				t_minimap;

typedef struct s_menu
{
	int			open;
	void		*img;
	int			height;
	int			width;
}				t_menu;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	void		*img;
	void		*start_img;
	char		*data;
	int			start;
	int			s_width;
	int			s_height;
	int			bpp;
	int			size_line;
	float		sin_angle;
	float		cos_angle;
	int			endian;
	int			mouse_last;
	t_menu		menu;
	t_player	player;
	t_map		*map;
	t_assets	assets;
	t_texture	tex;
	t_door		**doors;
	t_anim		anim;
}				t_game;

// Parsing
int				check_map_name(char *str);
int				check_map_input(t_map *map);
int				check_spaces_inside(t_map *map);
int				validate_map(t_map *map);
int				define_assets(char *filename, t_assets *assets);
void			define_map_size(t_map *map, char *file, t_assets *assets);
char			**read_map(char *file, t_map *map, t_assets *assets);
int				get_assets(t_assets *assets, char *line, char *tmp,
					char **tmp_split);
int				get_fc(t_assets *assets, char *line, char *tmp,
					char **tmp_split);
int				verif_read_map(char **line, t_assets *assets, int fd,
					t_map *map);
int				skip_assets(char **line, t_assets *assets, int fd, t_map *map);
void			map_pad_utils(int x, int y, char **map, char **new);

// Movements & Player
int				check_player_pos(t_map *map, t_player *player);
void			cam_move_right(t_game *game, double rot, double old_dir_x,
					double old_plane_x);
int				key_hook(int keycode, void *param);
int				key_press(int keycode, t_game *game);
int				key_release(int keycode, t_game *game);
int				move_player(t_game *game);
void			move_with_angle(t_game *game, float speed);

// Raycasting
void			put_pixel(int x, int y, int color, t_game *game);
void			clear_image(t_game *game);
float			distance(float x, float y);
int				get_rgb(char **rgb);
t_texture		get_texture(t_game *g, t_ray *r);
void			perform_dda(t_game *g, t_ray *r);
void			init_step(t_game *g, t_ray *r);
void			prepare_draw(t_game *g, t_ray *r, t_draw *d, t_texture tex);
void			draw_column(t_game *g, int x, t_ray *r, t_draw *d);
int				load_texture(void *mlx, char *path, t_texture *tex);
void			put_pixel(int x, int y, int color, t_game *game);
void			clear_image(t_game *game);

// Free & Close
int				close_window(t_game *game);
int				msg(char *str1, char *str2, int erno);
void			free_game(t_game *game);
void			free_map(char **map);
void			free_assets(t_assets assets);
void			destroy_images(t_game *game);
void			destroy_images_full(t_game *game);

// Bonus
int				init_doors(t_game *game);
int				init_game(t_map *map, t_game *game);
int				init_window(t_game *game);
int				init_menu(t_game *game);
int				starting(t_game *game);
void			free_doors(t_game *game);
void			destroy_anim(t_game *game);
int				clean_exit(t_game *game, int flag);
int				load_anim(t_game *game, t_anim *a);
void			animate(t_anim *anim);
void			update_doors(t_game *game);
void			move_mouse(int x, int y, t_game *game);
void			draw_map(t_map *map, t_game *game);
void			prepare_draw(t_game *g, t_ray *r, t_draw *d, t_texture tex);
void			all_hook(t_game *game);
int				get_anim(t_assets *assets, char *line);

#endif