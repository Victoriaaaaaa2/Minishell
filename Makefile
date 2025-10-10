# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/14 18:53:43 by zhwu              #+#    #+#              #
#    Updated: 2025/10/10 18:07:15 by zhwu             ###   ########.fr        #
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
SRC = src/main/main.c\
	src/lexer/lexer.c\
	src/lexer/lexer_utils.c\
	src/lexer/token_lst_utils.c\
	src/lexer/tokens.c\
	src/parser/ast_builder.c\
	src/parser/parser.c\
	src/parser/grammar.c\
	src/parser/parser_lst_utils.c\
	src/utils/init.c\
	src/utils/cleanup_exit.c\
	src/exec/exec_heredoc.c\
	src/exec/exec.c\
	src/exec/list_to_array.c\
	src/exec/exec_cmd.c\
	src/exec/exec_pipe.c\
	src/exec/redirection.c\
	src/exec/exec_utils.c\
	src/builtins/echo.c\
	src/builtins/cd.c\
	src/builtins/pwd.c\
	src/builtins/export.c\
	src/builtins/export_utils.c\
	src/builtins/unset.c\
	src/builtins/env.c\
	src/builtins/exit.c\
	src/signals/global.c


# int							ft_echo(char **argv);
# int							ft_cd(int argc, char **argv, t_list *envp_list, t_data *data);
# // int							mysh_help(char **builtin_cmd);
# int							ft_pwd(char **argv, t_list *envp_list);
# int							ft_export(char **argv, t_list *envp_list, t_data *data);
# int							ft_unset(char **argv, t_list *envp_list);
# int							ft_env(t_list *envp);
# int							ft_exit(int argc, char **argv);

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
