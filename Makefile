# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: doda-cun <doda-cun@student.codam.nl>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/25 17:22:57 by doda-cun          #+#    #+#              #
#    Updated: 2025/05/06 18:36:15 by doda-cun         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long

LIBFT_DIR = ./libft
LIBFT_A = $(LIBFT_DIR)/libft.a
MLX_DIR_LINUX = ./mlx_linux
MLX_DIR_OS = ./mlx_os
MLX_MAKEFILE = Makefile
MLX_CLEAN_MAKEFILE = Cleanfile
INC = inc/
SRCS_DIR = src/

CC = cc
CFLAGS = -Wall -Wextra -Werror -g -I$(INC) -I$(LIBFT_DIR) -I$(MLX_DIR_LINUX) -I$(MLX_DIR_OS) -fsanitize=address
MLX_FLAGS_LINUX = -L$(MLX_DIR_LINUX) -lmlx_Linux -L/usr/lib/X11 -lXext -lX11 -lXrandr -lXinerama -lXcursor
MLX_FLAGS_MAC = -L$(MLX_DIR_OS) -lmlx -framework OpenGL -framework AppKit

ifeq ($(shell uname), Darwin)
    MLX_FLAGS = $(MLX_FLAGS_OS)
    MLX_DIR = $(MLX_DIR_OS)
else
    MLX_FLAGS = $(MLX_FLAGS_LINUX)
    MLX_DIR = $(MLX_DIR_LINUX)
endif

RM = rm -rf

SRCS = $(SRCS_DIR)main.c \
		$(SRCS_DIR)map_parser.c \
		$(SRCS_DIR)utils.c \
		$(SRCS_DIR)render.c \
		$(SRCS_DIR)cleanup.c \
		$(SRCS_DIR)game_logic.c \
		$(SRCS_DIR)textures.c \
		$(SRCS_DIR)flood_fill.c \
		$(SRCS_DIR)map_parser_utils.c \

OBJS = $(SRCS:.c=.o)

.c.o:
	$(CC) $(CFLAGS) -c -o $@ $<

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT_A) $(MLX_DIR)/libmlx.a
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LIBFT_A) $(MLX_FLAGS)

$(LIBFT_A):
	make -C $(LIBFT_DIR)

$(MLX_DIR)/libmlx.a:
	make -C $(MLX_DIR) -f $(MLX_MAKEFILE)

clean:
	make -C $(MLX_DIR)	clean
	make -C $(LIBFT_DIR) clean
	$(RM) $(OBJS)

fclean: clean
	make -C $(LIBFT_DIR) fclean
	$(RM) $(NAME)

re: fclean all

debug:
    @echo "SRCS: $(SRCS)"

.PHONY: all clean fclean re debug
