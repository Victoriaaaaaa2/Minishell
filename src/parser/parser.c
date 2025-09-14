/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 16:14:06 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/14 21:04:20 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*mysh_read_line(void)
{
	char	*line;
	size_t	bufsize;

	line = NULL;
	getline(&line, &bufsize, stdin);
	return (line);
}

char	**mysh_split_line(char *line)
{
	int		buffer_size;
	int		position;
	char	**tokens;
	char	*token;

	buffer_size = MYSH_TOK_BUFFER_SIZE;
	position = 0;
	tokens = (char **)malloc(sizeof(char *) * buffer_size);
	token = strtok(line, MYSH_TOK_DELIM);
	while (token)
	{
		tokens[position++] = token;
		token = strtok(NULL, MYSH_TOK_DELIM);
	}
	tokens[position] = NULL;
	return (tokens);
}

int	mysh_launch(char **args, char **envp)
{
	pid_t	pid;
	pid_t	wpid;
	int		status;

	pid = fork();
	if (!pid)
	{
		if (execve(args[0], args, envp) == -1)
			perror("Mysh error at execve\n");
		exit(1);
	}
	else
	{
		wpid = waitpid(pid, &status, WUNTRACED);
		while (!WIFEXITED(status) && !WIFSIGNALED(status))
			wpid = waitpid(pid, &status, WUNTRACED);
	}
	return (1);
}

int	mysh_execute(char **args, char **envp)
{
	int				i;
	const char		*builtin_cmd[] = {
		"cd",
		"help",
		"exit"
	};
	t_builtin_func	*builtin_func;

	builtin_func = (t_builtin_func *)malloc(sizeof(t_builtin_func) * 3);
	if (!builtin_func)
		return (1);
	builtin_func[0] = mysh_cd;
	builtin_func[1] = mysh_help;
	builtin_func[2] = mysh_exit;
	if (args[0] == NULL)
		return (1);
	i = 0;
	while (i < 3)
	{
		if (!ft_strncmp(args[0], builtin_cmd[i], ft_strlen(args[0])))
			return ((*builtin_func[i])(args));
		i++;
	}
	return (mysh_launch(args, envp));
}
