# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/11/28 18:15:27 by dkittaya          #+#    #+#              #
#    Updated: 2025/04/10 15:26:28 by dkittaya         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC			=	cc

CFLAGS		=	-Wall -Wextra -Werror -g3

SRCS		=	$(addprefix src/, ft_putchar.c ft_putstr.c ft_strcpy.c ft_strdup.c ft_strlen.c)

OBJ 		=	$(SRCS:.c=.o)

NAME 		=	libft.a

all: $(NAME)

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@ 

$(NAME): $(OBJ)
	@ar rc $(NAME) $(OBJ)

clean:
	@rm -f $(OBJ)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: clean fclean all re
