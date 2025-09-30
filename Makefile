# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/14 18:53:43 by zhwu              #+#    #+#              #
#    Updated: 2025/09/30 15:11:05 by bkaras-g         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

CC = cc

LIBFT_DIR = libft

LIBFT = $(LIBFT_DIR)/libft.a

INC = -L$(LIBFT_DIR) -lft

CFLAGS = -Wall -Werror -Wextra -MMD -MP -ggdb

GNU_FLAGS = -lreadline

DFLAGS = -ggdb


#mode debug avec mysh
# SRC = src/utils/cleanup_exit.c\
# 	src/main/main.c\
# 	src/parser/parser.c\
# 	src/builtins/cd.c\
# 	src/builtins/exit.c\
# 	src/exec/exec_cmd.c\
# 	src/lexer/debug.c

#mode vrai
# SRC = src/lexer/lexer.c\
# 	src/lexer/debug.c\
# 	src/lexer/lexer_utils.c\
# 	src/lexer/token_lst_utils.c\
# 	src/lexer/tokens.c\
# 	src/utils/cleanup_exit.c\

#nouvelle architecture
SRC = src/lexer_new_architecture/lexer_new.c\
	src/debug/debug.c\
	src/lexer_new_architecture/lexer_utils_new.c\
	src/lexer_new_architecture/token_lst_utils_new.c\
	src/lexer_new_architecture/tokens_new.c\
	src/utils/cleanup_exit.c\

OBJ = $(SRC:.c=.o)

DEP = $(OBJ:.o=.d)

all: $(LIBFT) $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ) $(LIBFT) $(INC) $(GNU_FLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	make -C $(LIBFT_DIR)

clean:
	rm -rf $(OBJ) $(DEP)
	make clean -C $(LIBFT_DIR)

fclean: clean
	rm -rf $(NAME)
	make fclean -C $(LIBFT_DIR)

re: fclean all

debug: CFLAS += $(DFLAGS)

debug: re

valgrind: debug
	valgrind --leak-check=full --show-leak-kinds=all \
		--track-origins=yes --quiet ./$(NAME)

-include $(DEP)

.PHONY: re all fclean clean
