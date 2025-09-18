/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:50:11 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/18 17:22:31 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define MYSH_TOK_DELIM " \t\r\n"
# define MYSH_TOK_BUFFER_SIZE 64

# include "../libft/libft.h"
# include <fcntl.h>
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
	END,
	AND,
	OR,
	PAREN_OPEN,
	PAREN_CLOSE,
}							t_token_type;

typedef enum e_node_type
{	
	NODE_COMMA,
	NODE_PIPE,
	NODE_REDIR_IN,
	NODE_REDIR_OUT,
	NODE_REDIR_APPEND

}							t_node_type;

typedef struct s_token
{
	char					*name;
	t_token_type			type;
	struct s_token			*next;
}							t_token;

// typedef struct s_ast
// {
// 	t_node_type				type;
// 	union
// 	{
// 		struct
// 		{
// 			struct s_node	*left;
// 			struct s_node	*right;
// 		} s_op;
// 		t_cmd				cmd;
// 	} u_data;
// }							t_ast;

typedef int					(*t_builtin_func)(char **);

int							mysh_cd(char **args);
int							mysh_help(char **builtin_cmd);
int							mysh_exit(char **args);
char						**mysh_split_line(char *line);
int							mysh_execute(char **args, char **envp);
void						execute(char *argv, char **envp);
void						error_exit(char *msg);

#endif