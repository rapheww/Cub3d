# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rchaumei <rchaumei@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/12 14:58:34 by lchambos          #+#    #+#              #
#    Updated: 2026/05/02 16:29:58 by rchaumei         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc -Wall -Wextra -Werror -g3

NAME = cub3D

SRC =	srcs/main.c \
		srcs/utils/free.c \
		srcs/raycasting/player.c \
		srcs/raycasting/stuff_utils.c \
		srcs/raycasting/draw_stuff.c \
		srcs/utils/utils.c \
		srcs/parsing/check_assets.c \
		srcs/parsing/get_assets.c \
		srcs/parsing/make_map.c \
		srcs/parsing/check_map.c \
		srcs/parsing/flood_fill.c \
		srcs/hooks/keys.c \
		srcs/hooks/hooks.c \
		GNL/get_next_line.c \
		GNL/get_next_line_utils.c

OBJ = $(SRC:.c=.o)

NAME_BONUS = cub3D_bonus

SRC_BONUS =	srcs_bonus/main_bonus.c \
			srcs_bonus/main_init_bonus.c \
			srcs_bonus/utils/free_bonus.c \
			srcs_bonus/raycasting/player_bonus.c \
			srcs_bonus/raycasting/stuff_utils_bonus.c \
			srcs_bonus/raycasting/draw_stuff_bonus.c \
			srcs_bonus/raycasting/move_player_bonus.c \
			srcs_bonus/raycasting/helper_bonus.c \
			srcs_bonus/utils/utils_bonus.c \
			srcs_bonus/utils/animations_bonus.c \
			srcs_bonus/utils/draw_minimap_bonus.c \
			srcs_bonus/parsing/check_assets_bonus.c \
			srcs_bonus/parsing/asssets_anim_bonus.c \
			srcs_bonus/parsing/get_assets_bonus.c \
			srcs_bonus/parsing/make_map_bonus.c \
			srcs_bonus/parsing/check_map_bonus.c \
			srcs_bonus/parsing/flood_fill_bonus.c \
			srcs_bonus/hooks/keys_bonus.c \
			srcs_bonus/hooks/hooks_bonus.c \
			GNL/get_next_line.c \
			GNL/get_next_line_utils.c

OBJ_BONUS = $(SRC_BONUS:.c=.o)

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

MLX_DIR = minilibx-linux
MLX = $(MLX_DIR)/libmlx.a

MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

all: $(LIBFT) $(MLX) $(NAME)

$(LIBFT):
	make -C $(LIBFT_DIR)

$(MLX):
	make -C $(MLX_DIR)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LIBFT) $(MLX_FLAGS) -o $(NAME)
	@printf "\033[1;92mCub3D ready to play!\n\033[0;39m"

$(NAME_BONUS): $(OBJ_BONUS)
	$(CC) $(OBJ_BONUS) $(LIBFT) $(MLX_FLAGS) -o $(NAME_BONUS)
	@printf "\033[1;96mCub3D bonus ready to play!\n\033[0;39m"

bonus: $(LIBFT) $(MLX) $(NAME_BONUS)

clean:
	make clean -C $(LIBFT_DIR)
	make clean -C $(MLX_DIR)
	rm -f $(OBJ) $(OBJ_BONUS)

fclean: clean
	make fclean -C $(LIBFT_DIR)
	rm -f $(NAME) $(NAME_BONUS)

re: fclean all

.PHONY: all clean fclean re bonus
