# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/14 18:53:43 by zhwu              #+#    #+#              #
#    Updated: 2025/11/20 20:47:09 by zhwu             ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


.SILENT:

NAME = minishell

CC = cc

LIBFT_DIR = libft

LIBFT = $(LIBFT_DIR)/libft.a

INC = -L$(LIBFT_DIR) -lft

CFLAGS = -Wall -Werror -Wextra -MMD -MP -g3

GNU_FLAGS = -lreadline

VFLAGS = -g

DFLAGS = -ggdb

#mode debug
SRC = src/main/main.c\
	src/lexer/lexer.c\
	src/lexer/lexer_utils.c\
	src/lexer/token_lst_utils.c\
	src/parser/syntax_check.c\
	src/parser/syntax_error_handling.c\
	src/parser/ast_builder.c\
	src/parser/ast_builder_utils.c\
	src/parser/parser.c\
	src/parser/parser_utils.c\
	src/parser/grammar.c\
	src/parser/parser_lst_utils.c\
	src/parser/parser_heredoc.c\
	src/utils/init.c\
	src/utils/cleanup_exit.c\
	src/utils/utils.c\
	src/exec/exec_heredoc.c\
	src/exec/exec.c\
	src/exec/expand_ast.c\
	src/exec/expander.c\
	src/exec/expander_utils.c\
	src/exec/get_dollar.c\
	src/exec/split_expander.c\
	src/exec/list_to_array.c\
	src/exec/exec_cmd.c\
	src/exec/exec_pipe.c\
	src/exec/redirection.c\
	src/exec/exec_utils.c\
	src/builtins/echo.c\
	src/builtins/cd.c\
	src/builtins/cd_utils.c\
	src/builtins/pwd.c\
	src/builtins/export.c\
	src/builtins/export_utils.c\
	src/builtins/unset.c\
	src/builtins/env.c\
	src/builtins/exit.c\
	src/signals/signals_handling.c\
	src/signals/signals_setting.c\
	src/debug/print_ast.c\
	src/debug/debug.c

#mode vrai
# SRC = src/main/main.c\
# 	src/lexer/lexer.c\
# 	src/lexer/lexer_utils.c\
# 	src/lexer/token_lst_utils.c\
# 	src/parser/syntax_check.c\
# 	src/parser/syntax_error_handling.c\
# 	src/parser/ast_builder_Ben.c\
# 	src/parser/parser.c\
# 	src/parser/parser_utils.c\
# 	src/parser/grammar.c\
# 	src/parser/parser_lst_utils.c\
# 	src/utils/init.c\
# 	src/utils/cleanup_exit.c\
# 	src/exec/exec_heredoc.c\
# 	src/exec/exec.c\
# 	src/exec/list_to_array.c\
# 	src/exec/exec_cmd.c\
# 	src/exec/exec_pipe.c\
# 	src/exec/redirection.c\
# 	src/exec/exec_utils.c\
# 	src/builtins/echo.c\
# 	src/builtins/cd.c\
# 	src/builtins/pwd.c\
# 	src/builtins/export.c\
# 	src/builtins/export_utils.c\
# 	src/builtins/unset.c\
# 	src/builtins/env.c\
# 	src/builtins/exit.c\
# 	src/signals/global.c

OBJ = $(SRC:.c=.o)

DEP = $(OBJ:.o=.d)

all: $(LIBFT) $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ) $(LIBFT) $(INC) $(GNU_FLAGS)
	@echo  "Mandatory part compilation ok"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	make -C $(LIBFT_DIR) 1>/dev/null

clean:
	rm -rf $(OBJ) $(DEP)
	make clean -C $(LIBFT_DIR) 1>/dev/null
	@echo  "Clean done"

fclean: clean
	rm -rf $(NAME)
	make fclean -C $(LIBFT_DIR) 1>/dev/null

re: fclean all

debug: CFLAGS += $(DFLAGS)

debug: re

valgrind: all
	valgrind --suppressions=./_dev_tools/.ignore_rl_leaks.supp --trace-children=yes --leak-check=full --show-leak-kinds=all \
		--track-origins=yes --track-fds=yes -q ./$(NAME)


# valgrind: all
# 	valgrind --leak-check=full --show-leak-kinds=all \
# 		--track-origins=yes --track-fds=yes ./$(NAME)


# valgrind: all
#     valgrind --suppressions=./_dev_tools/.ignore_rl_leaks.supp --trace-children=yes --leak-check=full --track-origins=yes --track-fds=yes -s ./minishell

-include $(DEP)

.PHONY: re all fclean clean
