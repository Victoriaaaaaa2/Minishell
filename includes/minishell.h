/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:50:11 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/14 15:40:40 by bkaras-g         ###   ########.fr       */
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
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

extern int					g_exit_status;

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
}							t_token_type;

typedef enum e_root_type
{
	NODE_AND,
	NODE_OR,
	NODE_PIPE,
	NODE_COMMAND
}							t_node_type;

typedef struct s_env
{
	char					*key;
	char					*value;
}							t_env;

typedef struct s_part
{
	char					*str;
	int						status;
}							t_part;

typedef struct s_token
{
	char					*name;
	t_token_type			type;
	t_list					*part_begin;
	struct s_token			*next;
}							t_token;

typedef enum e_redir_type
{
	R_NONE,
	R_OUT,    // >
	R_APPEND, // >>
	R_IN,     // <
	R_HEREDOC // <<
}							t_redir_type;

typedef struct s_redir
{
	char					*target;
	t_redir_type			redir_type;
	int						near_newline;
	// int heredoc_fd; // generalize to fd ?
	// to save the file descriptor for the infiles and outfiles too
	int						to_expand;
}							t_redir;

typedef struct s_cmd
{
	char					**argv;
	int						argc;
	// t_redir					*redirs;
	t_list					*redirs_in;
	t_list					*redirs_out;
	char					*path;
	pid_t					pid;
	int						infile;
	int						outfile;
	int						is_builtin;
}							t_cmd;
/*
 * before freeing
 */
typedef struct s_ast
{
	t_node_type				type;
	union
	{
		struct
		{
			struct s_ast	*left;
			struct s_ast	*right;
		} s_op;
		t_cmd				cmd;
	} u_ast;
}							t_ast;

typedef struct s_data
{
	char					*line;
	t_token					*token_begin;
	t_token					*token;
	int						cur;
	int						building_word;
	int						status;
	t_list					*envp_list;
	t_list					*part_begin;
	t_ast					*ast;
}							t_data;

typedef int					(*t_builtin_func)(char **);

/* ---------- Builtins ---------- */
int							ft_echo(char **argv);
int							ft_cd(int argc, char **argv, t_list *envp_list,
								t_data *data);
// int							mysh_help(char **builtin_cmd);
int							ft_pwd(char **argv);
int							ft_export(char **argv, t_list *envp_list,
								t_data *data);
int							ft_unset(char **argv, t_list *envp_list);
int							ft_env(t_list *envp);
int							ft_exit(int argc, char **argv);
// int							mysh_execute(char **args, char **envp);
// void						execute(char **cmd_args, char **envp);

/* ---------- Export_utils ---------- */
void						ft_list_sort(t_list **begin_list, int (*cmp)());
int							ft_cmp(void *a, void *b);
int							print_sorted_env(t_list *envp_list);
int							is_valid_identifier(char *s);

/* ---------- Cleanup_exit ---------- */
void						ft_lstclear_part(t_list **part_begin);
void						ft_lstclear_token(t_token **token_list);
void						ft_free_env(void *content);
void						error_exit(char *msg, t_data *data);
void						ft_clean_up(t_data *data);
// char				**mysh_split_line(char *line);

/* ---------- Debug ---------- */
const char					*token_type_to_str(t_token_type type);
void						ft_print_token_list(t_token *token_list);
void						ft_print_part_list(t_list *list_begin);

/* ---------- Lexer_lst_utils ---------- */
void						ft_lstadd_back_token(t_token **lst, t_token *new);
t_token						*ft_lstnew_token(t_data *data);
t_token						*ft_new_metachar_token(t_data *data);
t_token						*ft_new_word_token(t_data *data);

/* ---------- Init ---------- */
void						init_data(t_data *data, char *line);
int							key_len(char *v);
int							value_len(char *v);
void						init_envp_list(char **envp, t_data *data);

/* ---------- Lexer_utils ---------- */
int							is_meta_char(char c);
int							is_control_operator(char c);
int							is_valid_char(char c);

/* ---------- Lexer ---------- */
int							lexer(char *line, t_data *data);

/* ---------- Parser_lst_utils ---------- */
t_ast						*ft_init_cmd_node(t_data *data);
t_ast						*new_op_node(t_node_type type, t_ast *left,
								t_ast *right, t_data *data);
// t_redir						*new_redir_node(const char *target,
// 								t_redir_type type, t_data *data);
// void						add_redir(t_redir **redir, t_redir *new);

/* ---------- Grammar ---------- */
t_ast						*cmd_node_ast(t_data *data);

/* ---------- Parser ---------- */
int							ft_is_token_control_operator(t_token *token);
int							ft_is_a_redir(t_token *token);
int							ft_is_pipe_and_or(t_token *token);
int							ft_is_a_redir_in(t_token *token);
int							ft_is_a_redir_out(t_token *token);
int							count_argc(t_data *data);

int							ft_check_parenthesis(t_token *token);
int							ft_check_syntax(t_data *data, t_token *token);
void						ft_print_syntax_error(char *token_name);
void						ft_save_heredoc(t_data *data, char *str,
								t_list **heredocs);
void						ft_get_heredoc(char *delim);
void						ft_handle_syntax_error(t_data *data,
								t_list *heredocs, t_token *err_token);

t_ast						*parser(char *line, t_data *data);

t_token						*ft_search_and_or_root(t_token *t_begin, size_t len,
								size_t *root_idx);
t_token						*ft_search_pipe(t_token *t_begin, size_t len,
								size_t *root_idx);
t_ast						*ft_parse_and_or(t_data *data, t_token *t_begin,
								size_t len);
t_ast						*ft_parse_pipe(t_data *data, t_token *t_begin,
								size_t len);
t_ast						*ft_parse_cmd(t_data *data, t_token *cmd_begin,
								size_t len);

/* ---------- Exec_heredoc ---------- */
void						write_temp(char *delim, t_data *data);

/* ---------- Exec_pipe ---------- */
void						close_fds(int fd_in, int fd_out);
int							exec_pipe(t_ast *ast, t_data *data,
								t_list *envp_list);

/* ---------- Exec_cmd ---------- */
char						**list_to_array(t_list *envp_list, t_data *data);
void						execute(char **cmd_args, t_list *envp_list,
								t_data *data);
int							exec_cmd(t_ast *ast, t_data *data,
								t_list *envp_list);

/* ---------- Redirection ---------- */
void						open_infile(t_ast *cmd, t_data *data);
void						open_outfile(t_ast *cmd, t_data *data);

/* ---------- Exec ---------- */
int							exec(t_ast *ast, t_data *data, t_list *envp_list);

#endif
