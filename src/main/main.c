/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:49:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/14 20:58:33 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	error_exit(char *msg)
{
	perror(msg);
	exit(1);
}

void	while_loop(char *line, char **args, int status, char **envp)
{
	char	path[100];
	char	now[200] = "[mysh ";

	while (status)
	{
		getcwd(path, 100);
		strcat(now, path);
		strcat(now, " ]$");
		printf("%s", now);
		line = mysh_read_line();
		args = mysh_split_line(line);
		status = mysh_execute(args, envp);
		free(line);
		free(args);
	}
}

void	mysh_loop(char **envp)
{
	char	*line;
	char	**args;
	int		status;

	line = NULL;
	args = NULL;
	status = 1;
	while_loop(line, args, status, envp);
}

int	main(int argc, char **argv, char **envp)
{
	(void)(argc);
	(void)(argv);
	mysh_loop(envp);
	return (0);
}
