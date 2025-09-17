/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:50:11 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/17 14:22:05 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define MYSH_TOK_DELIM " \t\r\n"
# define MYSH_TOK_BUFFER_SIZE 64

# include "../libft/libft.h"
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <readline/readline.h>
# include <fcntl.h>

typedef enum e_node_type
{
	NODE_COMMAND,
	NODE_PIPE,
	NODE_REDIR_IN,
	NODE_REDIR_OUT,
	NODE_REDIR_APPEND
}	t_node_type;

typedef	struct s_ast
{
	t_node_type 	type;
	char			**argv;
	char			*filename;
	struct s_ast	*left;
	struct s_ast	*right;
}	t_ast;

typedef int	(*t_builtin_func)(char **);

int		mysh_cd(char **args);
int		mysh_help(char **builtin_cmd);
int		mysh_exit(char **args);
char	**mysh_split_line(char *line);
int		mysh_execute(char **args, char **envp);
void	execute(char *argv, char **envp);
void	error_exit(char *msg);



#endif