/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:50:11 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/26 16:55:31 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define MYSH_TOK_DELIM " \t\r\n"
# define MYSH_TOK_BUFFER_SIZE 64

# include "../libft/libft.h"
# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

extern volatile sig_atomic_t	g_sig_flag;
// extern int						g_exit_status;

typedef enum e_token_type
{
	WORD,
	PIPE,
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPEND,
	HEREDOC,
	AND,
	OR,
	PAREN_OPEN,
	PAREN_CLOSE,
}								t_token_type;

typedef enum e_root_type
{
	NODE_AND,
	NODE_OR,
	NODE_PIPE,
	NODE_COMMAND
}								t_node_type;

typedef struct s_env
{
	char						*key;
	char						*value;
}								t_env;

typedef struct s_part
{
	char						*str;
	int							status;
}								t_part;

typedef struct s_token
{
	char						*name;
	t_token_type				type;
	// t_list					*part_begin;
	// struct s_token			*next;
}								t_tkn;

typedef enum e_redir_type
{
	R_NONE,
	R_OUT,    // >
	R_APPEND, // >>
	R_IN,     // <
	R_HEREDOC // <<
}								t_redir_type;

typedef struct s_redir
{
	char						*target;
	t_redir_type				redir_type;
	// int						near_newline;
	int hdoc_fd; // generalize to fd ?
	// to save the file descriptor for the infiles and outfiles too
	int							to_expand;
}								t_redir;

// typedef struct s_pfd
// {
// 	int							pfd[2];
// }								t_pfd;

typedef struct s_cmd
{
	char						**argv;
	t_list						*argv_expanded;
	int							argc;
	// t_redir					*redirs;
	t_list						*redirs_in;
	t_list						*redirs_out;
	char						*path;
	pid_t						pid;
	int							infile;
	int							outfile;
	int							is_builtin;
}								t_cmd;
/*
 * before freeing
 */
typedef struct s_ast
{
	t_node_type					type;
	union
	{
		struct
		{
			struct s_ast		*left;
			struct s_ast		*right;
		} s_op;
		t_cmd					cmd;
	} u_ast;
}								t_ast;

typedef struct s_data
{
	char						*line;
	t_list						*token_begin;
	t_list						*token;
	int							cur;
	// int							building_word;
	// int							part_status;
	int							status;
	int							signal_received;
	t_list						*envp_list;
	// t_list						*part_begin;
	t_ast						*ast;
	t_list						*pfd_list;
	t_list						*heredocs;
	int							pwd_lost;
	char						*pwd;
	char						*oldpwd;
	int							oldpwd_unset;
}								t_data;

typedef struct s_exec_pipe
{
	int							*pipefd;
	int							previous_pfd_write;
	pid_t						right_pid;
}								t_exec_pipe;

typedef int						(*t_builtin_func)(char **);

/* ---------- Builtins ---------- */
int								ft_echo_builtin(char **argv);
char							*ft_getenv(char *env, t_list *envp_list,
									t_data *data);
int								ft_setenv(t_list **envp_list, char *key,
									char *value, t_data *data);
int								is_relative_path(char *path);
char							*get_new_path(char *pwd, char *argv,
									t_data *data);
void							malloc_and_add_env(char *key, char *value,
									t_data *data);
int								ft_cd_builtin(int argc, char **argv,
									t_list *envp_list, t_data *data);
int								ft_pwd_builtin(t_data *data);
int								ft_export_builtin(char **argv, t_data *data);
int								ft_unset_builtin(char **argv,
									t_list **envp_list, t_data *data);
int								ft_env_builtin(int argc, t_list *envp);
int								ft_exit_builtin(int argc, char **argv,
									t_data *data, int is_child);
char							*ft_getenv(char *env, t_list *envp_list,
									t_data *data);
void							add_env(t_list **envp_list, char *key,
									char *value, t_data *data);
/* ---------- Export_utils ---------- */
int								ft_cmp(void *a, void *b);
int								print_sorted_env(t_list *envp_list);
int								is_valid_identifier(char *s);
char							*get_key(char *s, t_data *data);
char							*get_value(char *s, t_data *data);

/* ---------- Lexer_lst_utils ---------- */
t_tkn							*ft_new_token(t_data *data);
t_tkn							*ft_new_metachar_token(t_data *data);
t_tkn							*ft_new_word_token(t_data *data);
void							ft_lstnew_token(t_data *data, t_tkn *new);

/* ---------- Init ---------- */
void							init_data(t_data *data);
int								key_len(char *v);
int								value_len(char *v);
void							init_envp_list(char **envp, t_data *data);

/* ---------- Lexer_utils ---------- */
int								is_meta_char(char c);
int								is_single_and(char *str, int i);
int								is_control_operator(char c);
int								is_valid_char(char c);

/* ---------- Lexer ---------- */
int								lexer(t_data *data);

/* ---------- Parser_lst_utils ---------- */
t_ast							*ft_init_cmd_node(t_data *data);
// t_ast							*new_op_node(t_node_type type, t_ast *left,
// 									t_ast *right, t_data *data);
void							ft_lstadd_redir(t_redir *r, t_ast *cmd,
									t_data *data);

/* ---------- Grammar ---------- */
t_ast							*ft_create_cmd_node_ast(t_data *data);

/* ---------- Parser ---------- */
int								ft_is_token_control_operator(t_list *token);
int								ft_is_a_redir(t_list *token);
int								ft_is_pipe_and_or(t_list *token);
int								ft_is_a_redir_in(t_list *token);
int								ft_is_a_redir_out(t_list *token);
int								count_argc(t_data *data);

int								ft_check_paren_balance(t_list *token);
int								ft_check_syntax(t_data *data, t_list *token);
void							ft_print_syntax_error(char *token_name);
void							ft_save_hdoc(t_data *data, char *str,
									t_list **heredocs);
void							ft_get_heredoc(char *delim);
void							ft_handle_syntax_error(t_data *data,
									t_list *heredocs, t_list *err_token);

t_ast							*parser(t_data *data);

t_list							*ft_search_and_or_root(t_list *t_begin,
									size_t len, size_t *root_idx);
t_list							*ft_search_pipe(t_list *t_begin, size_t len,
									size_t *root_idx);
t_ast							*ft_parse_and_or(t_data *data, t_list *t_begin,
									size_t len);
t_ast							*ft_parse_pipe(t_data *data, t_list *t_begin,
									size_t len);
t_ast							*ft_parse_cmd(t_data *data, t_list *cmd_begin,
									size_t len);

/* ---------- Exec_heredoc ---------- */
int								ft_write_hdoc(char *delim, t_data *data);

/* ---------- Exec_pipe ---------- */
void							ft_pipe(int *pipefd, t_data *data);
int								ft_exec_pipe(t_ast *ast, t_data *data,
									t_list *envp_list, int previous_pfd_write);

/* ---------- Exec_cmd ---------- */
char							**ft_list_to_array(t_list *envp_list,
									t_data *data);
int								convert_exit_status(int status, t_data *data);
void							ft_exec_in_child(char **cmd_args,
									t_list *envp_list, t_data *data);
int								ft_exec_cmd(t_ast *ast, t_data *data,
									t_list *envp_list);
int								ft_is_builtin(char *s);
int								ft_exec_builtin_with_redirs(t_ast *ast,
									t_data *data, t_list *envp_list,
									int is_child);

/* ---------- Redirection ---------- */
int								ft_open_dup_infiles(t_ast *cmd, t_data *data,
									bool is_child);
int								ft_open_dup_outfiles(t_ast *cmd, t_data *data,
									bool is_child);

/* ---------- Exec ---------- */
t_list							*ft_split_expander(char *s, t_data *data);
bool							is_quote(char c);
char							*ft_strjoin_expand(char *s1, char *s2,
									t_data *data);
bool							is_char_to_expand(char c, bool first_char);
t_list							*direct_return(bool in_quotes, char *to_expand,
									t_data *data);
t_list							*replace_dollar_case_oldpwd(char *res,
									t_data *data);
t_list							*replace_dollar(bool in_quotes, char *res,
									t_data *data);
t_list							*get_dollar(bool in_quotes, char *to_expand,
									t_data *data);
char							*get_dollar_string(bool in_quotes,
									char *to_expand, t_data *data);
void							ft_expand_heredocs(t_list *redir, t_data *data);
char							*expand_quotes_inner(char *res, char *to_expand,
									t_data *data, char quote);
char							*expand_quotes(char *to_expand, t_data *data,
									char quote);
char							*get_single_quotes(char *to_expand,
									t_data *data);
t_list							*collecte_cards(t_data *data);
void							ft_wildcard(t_list **basic, t_data *data);
t_list							*sort_list(t_list *lst, int (*cmp)(void *,
										void *));
t_list							*get_basic(char *to_expand, t_data *data);
char							*expand_quotes_heredoc(char *str,
									char *to_expand, t_data *data, char quote);
char							*get_basic_string(char *to_expand,
									t_data *data);
char							*expand_hdoc_fname(char *to_expand,
									t_data *data);
char							*expand_string(char *to_expand, t_data *data);
void							single_quotes_concatenate(char *to_expand,
									t_list **head, t_data *data);
void							double_quotes_concatenate(char *to_expand,
									t_list **head, t_data *data);
void							basic_concatenate(char *to_expand,
									t_list **head, t_data *data);
t_list							*expand(char *to_expand, t_data *data);
void							ft_expand_ast(t_ast *ast, t_data *data);
int								ft_recursive_exec(t_ast *ast, t_data *data,
									t_list *envp_list, int previous_pfd_write);

/* ---------- Exec_utils ---------- */
int								ft_save_fds(int saved[2], t_data *data);
void							ft_restore_fds(int saved[2], t_data *data);
void							ft_handle_exec_error(t_data *data,
									char *cmd_path, char **envp_array);
char							*ft_get_cmd_path(char *cmd, t_list *envp_list,
									t_data *data);
int								convert_exit_status(int status, t_data *data);
int								ft_clear_and_wait(pid_t pid, t_data *data);
pid_t							ft_fork_and_check(t_data *data);

/* ---------- Cleanup_exit ---------- */
void							ft_lstclear_part(t_list **part_begin);
void							ft_free_token(void *cont);
void							ft_free_env(void *cont);
void							ft_free_redir(t_redir *r);
void							ft_exit_msh(int exit_code, char *msg,
									t_data *data);
void							ft_clean_up(t_data *data);
void							ft_light_clean_up(t_data *data);
void							free_split(char **cmd_args);
void							ft_free_ast(t_ast **node);
void							free_cmd(t_cmd *cmd);
void							ft_close_fds(int fd_in, int fd_out);
void							ft_close_all_pipes_fds(t_data *data);

/* ---------- Debug ---------- */
const char						*token_type_to_str(t_token_type type);
const char						*ast_type_to_str(t_node_type type);
void							ft_print_token_list(t_list *token_list);
void							ft_print_part_list(t_list *list_begin);
void							ft_print_envp_list(t_list *envp_list);
void							btree_apply_by_level(t_ast *root,
									void (*applyf)(int item, int current_level,
										int is_first_elem, t_ast *ast,
										int count));
void							print_item(int item, int current_level,
									int is_first_elem, t_ast *ast, int count);

/* ---------- Signals ---------- */
void							ft_setsig_main_process(void);
void							ft_setsig_parent(void);
void							ft_setsig_child(void);
// void							ft_setsig_hdoc_child(void);
// void							ft_setsig_hdoc_parent(void);
// void							ft_sigint_hdoc_parent(int sig);
void							ft_sigint_parent(int sig);
void							ft_sigint_main_process(int sig);
// void							ft_sigint_hdoc_child(int sig);
void							ft_sigquit_parent(int sig);

/* ---------- Utils ---------- */
int								ft_strcmp(const char *s1, const char *s2);
long							ft_atol(const char *nptr);
t_list							*dup_lstnew_check(const char *s, char *msg,
									t_data *data);
int								ft_isspace(char c);
t_list							*lstnew_and_check(char *content, char *msg,
									t_data *data);
char							*ft_strdup_and_check(char *s, char *msg,
									t_data *data);
#endif
