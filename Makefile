# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/11/28 18:15:36 by dkittaya          #+#    #+#              #
#    Updated: 2025/04/09 22:47:03 by dkittaya         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC				=	cc

FLAGS			=	-g3 -Wall -Wextra -Werror 

MLX_FLAGS		=	-lmlx -lXext -lX11

LDFLAGS			=	-lm

NAME			=	cub3d

MLX				=	minilibx-linux/libmlx_Linux.a

MLX_PATH		=	-L minilibx-linux/

MLX_INCLUDE		=	-I minilibx-linux/

LDLIBS			=	-lft

LIB				= 	libft/libft.a

LIB_PATH		=	-L libft/

LIBFT_INCLUDE	=	-I libft/

INCLUDE_PATH	=	./include/

SRC_PARSE_PATH	=	./src/parsing/

SRC_EXEC_PATH	=	./src/exec/

OBJ_DIR			=	./obj/

PARSE_FILE		=	
	
EXEC_FILE		=	main.c			\
					drawing.c		\
					map.c			\
					texture.c		\
					raycasting.c	\
					raycasting2.c	\
					draw_utils.c	\
					drawing2.c		\
					debug.c			\
					init.c			\
					player.c		\
					keys.c			\
					clean.c			\
					error.c

SRC_PARSE		=	$(addprefix $(SRC_PARSE_PATH), $(PARSE_FILE))

SRC_EXEC		=	$(addprefix $(SRC_EXEC_PATH), $(EXEC_FILE))

OBJ_PARSE		=	$(patsubst $(SRC_PARSE_PATH)%.c, $(OBJ_DIR)%.o, $(SRC_PARSE))

OBJ_EXEC		=	$(patsubst $(SRC_EXEC_PATH)%.c, $(OBJ_DIR)%.o, $(SRC_EXEC))

$(NAME): $(OBJ_PARSE) $(OBJ_EXEC) $(LIB) $(MLX)
	@$(CC) $(FLAGS) $(OBJ_PARSE) $(OBJ_EXEC) $(LIB_PATH) $(LIBFT_INCLUDE) $(LDLIBS) $(MLX_PATH) $(MLX_INCLUDE) $(MLX_FLAGS) -o $(NAME) $(LDFLAGS)
	@echo "cub3d compiled."
	
$(OBJ_DIR)%.o: $(SRC_PARSE_PATH)%.c | $(OBJ_DIR)
	@$(CC) $(FLAGS) -I$(INCLUDE_PATH) $(LIBFT_INCLUDE) $(MLX_INCLUDE) -c $< -o $@

$(OBJ_DIR)%.o: $(SRC_EXEC_PATH)%.c | $(OBJ_DIR)
	@$(CC) $(FLAGS) -I$(INCLUDE_PATH) $(LIBFT_INCLUDE) $(MLX_INCLUDE) -c $< -o $@

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

libft/libft.a:
	@$(MAKE) -C libft

all: $(NAME)

clean:
	@rm -f $(OBJ_PARSE) $(OBJ_EXEC)
	@rmdir $(OBJ_DIR) 2>/dev/null || true
	@$(MAKE) -C libft clean
	@echo "cleaned obj."
	
fclean: clean
	@rm -f $(NAME) 
	@$(MAKE) -C libft fclean
	@echo "cleaned binary."

re : fclean all

#valgrind --leak-check=full --show-leak-kinds=all --log-file=outfile ./cub3d

.PHONY: clean fclean all re bonus
