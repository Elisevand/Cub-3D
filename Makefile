# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: evan-dro <evan-dro@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/04 17:00:49 by ncapellu          #+#    #+#              #
#    Updated: 2025/06/16 17:43:41 by evan-dro         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D
SRC = main.c \
	init.c \
	init/mlx_init.c \
	parsing/check_map.c \
	parsing/check_map2.c \
	parsing/read_map.c \
	parsing/utils.c \
	parsing/utils2.c \
	parsing/map_is_close.c \
	parsing/valid_RGB.c \
	parsing/check_colors.c \
	parsing/check_texture.c \
	raycasting/movements_rotate.c \
	raycasting/movements.c \
	raycasting/raycasting.c \
	raycasting/raycasting2.c \
	raycasting/textures.c \
	raycasting/textures2.c \
	parsing/cleanup.c \
	parsing/diagonal_close.c \
	parsing/color_config.c \
	parsing/check_texture2.c \
	parsing/parse_texture.c \

OBJ = $(SRC:.c=.o)
OBJ_DIR = obj
OBJF = $(addprefix $(OBJ_DIR)/, $(OBJ))

CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -I. -Ilibft/includes -Iminilibx-linux
LDFLAGS = -Llibft -lft -Lminilibx-linux -lmlx -lXext -lX11 -lm

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
MLX_DIR = minilibx-linux
MLX = $(MLX_DIR)/libmlx.a

all: $(NAME)

$(NAME): $(OBJF) $(LIBFT) $(MLX)
	$(CC) $(CFLAGS) $(OBJF) $(LDFLAGS) -o $(NAME)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(LIBFT):
	@make -s -C $(LIBFT_DIR)

$(MLX):
	@make -s -C $(MLX_DIR) 2>/dev/null || make -C $(MLX_DIR)

clean:
	rm -rf $(OBJ_DIR)
	@make -s -C $(LIBFT_DIR) clean
	@make -s -C $(MLX_DIR) clean > /dev/null 2>&1

fclean: clean
	rm -f $(NAME)
	@make -s -C $(LIBFT_DIR) fclean

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus