# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/14 18:53:43 by zhwu              #+#    #+#              #
#    Updated: 2025/09/14 21:03:51 by zhwu             ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

CC = cc

LIBFT_DIR = libft

LIBFT = $(LIBFT_DIR)/libft.a

INC = -L$(LIBFT_DIR) -lft

HEAD = $(HEAD_DIR)/.h

CFLAGS = -Wall -Werror -Wextra -lreadline -g

SRC = src/builtins/cd.c\
	src/builtins/exit.c\
	src/main/main.c\
	src/parser/parser.c

all: $(LIBFT) $(NAME)

$(NAME): $(SRC)
	$(CC) $(CFLAGS) -o $(NAME) $(SRC) $(LIBFT) $(INC)

$(LIBFT):
	@make all -C$(LIBFT_DIR)

clean:
	make fclean -C$(LIBFT_DIR)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: re all fclean clean