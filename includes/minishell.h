/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:50:11 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/30 14:18:33 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define MYSH_TOK_DELIM " \t\r\n"
# define MYSH_TOK_BUFFER_SIZE 64

# include "../libft/libft.h"
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

typedef enum e_token_type
{
	WORD,
	PIPE,
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPEND,
	HEREDOC,
	SINGLE_AND,
	AND,
	OR,
	PAREN_OPEN,
	PAREN_CLOSE,
}					t_token_type;

typedef enum e_root_type
{
	// NODE_COMMA, //no need
	NODE_PIPE,
	NODE_REDIR_IN,
	NODE_REDIR_OUT,
	NODE_REDIR_APPEND,
	NODE_HEREDOC //++

}					t_root_type;

typedef struct s_part
{
	char			*str;
	int				status;
}					t_part;

typedef struct s_token
{
	char			*name;
	t_token_type	type;
	t_list			*part_begin;
	struct s_token	*next;
}					t_token;

typedef struct s_data
{
	char			*line;
	t_token			*token_begin;
	t_token			*token;
	// int				start_index;
	// int				end_index;
	int				cur;
	int				building_word;
	int				status;
	t_list			*part_begin;
}					t_data;

// typedef struct s_ast
// {
// 	t_root_type				type;
// 	union
// 	{
// 		struct
// 		{
// 			struct s_ast	*left;
// 			struct s_ast	*right;
// 		} s_op;
// 		t_cmd				cmd;
// 	} u_data;
// }							t_ast;

typedef int			(*t_builtin_func)(char **);

int					mysh_cd(char **args);
int					mysh_help(char **builtin_cmd);
int					mysh_exit(char **args);
int					mysh_execute(char **args, char **envp);
void				execute(char *argv, char **envp);

void				ft_lstclear_part(t_list **part_begin);
void				ft_lstclear_token(t_token **token_list);
void				error_exit(char *msg, t_data *data);
// char				**mysh_split_line(char *line);

const char			*token_type_to_str(t_token_type type);
void				ft_print_token_list(t_token *token_list);
void				ft_print_part_list(t_list *list_begin);

void				ft_lstadd_back_token(t_token **lst, t_token *new);
t_token				*ft_lstnew_token(t_data *data);
t_token				*ft_new_metachar_token(t_data *data);
t_token				*ft_new_word_token(t_data *data);

// void				init_data(t_data *data, char *line);
void				init_data_new(t_data *data, char *line);
int					is_meta_char(char c);
int					is_control_operator(char c);

// void				ft_create_part(t_data *data);
void				ft_create_part_new(t_data *data);
// void				handle_single_quotes(t_data *data);
// void				handle_double_quotes(t_data *data);
// void				create_word(t_data *data);
// void				create_token_operator(t_data *data);
void				create_word_new(t_data *data);
void				create_token_operator_new(t_data *data);


t_data				parser(char *line);

// t_data				lexer(char *line);
t_data				lexer_new(char *line);

#endif
