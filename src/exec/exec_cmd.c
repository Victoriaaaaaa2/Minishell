/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 11:53:58 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/07 17:41:18 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	free_split(char **cmd_args)
{
	int	i;

	i = 0;
	if (!cmd_args)
		return ;
	while (cmd_args && cmd_args[i])
	{
		free(cmd_args[i]);
		i++;
	}
	free(cmd_args);
}

char	**get_paths(char **envp)
{
	char	**paths;
	char	*path_env;
	int		i;

	paths = NULL;
	path_env = NULL;
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
		{
			path_env = envp[i] + 5;
			break ;
		}
		i++;
	}
	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	return (paths);
}

char	*get_complete_path(char *cmd, char **envp)
{
	char	**paths;
	char	*cmd_path;
	char	*temp;
	int		i;

	paths = get_paths(envp);
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		temp = ft_strjoin(paths[i], "/");
		cmd_path = ft_strjoin(temp, cmd);
		free(temp);
		if (access(cmd_path, X_OK) == 0)
			return (free_split(paths), cmd_path);
		free(cmd_path);
		i++;
	}
	return (free_split(paths), NULL);
}

char	*get_cmd_path(char *cmd, char **envp)
{
	if (cmd[0] == '/' || (cmd[0] == '.' && cmd[1] == '/'))
    {
        if (access(cmd, X_OK) == 0)
            return (ft_strdup(cmd));
        else
            return (NULL);
    }
	else
		return (get_complete_path(cmd, envp));
}

void	execute(char **cmd_args, char **envp)
{
	char	*cmd_path;

	cmd_path = get_cmd_path(cmd_args[0], envp);
	if (!cmd_path)
	{
		free_split(cmd_args);
		exit(127);
	}
	execve(cmd_path, cmd_args, envp);
	free_split(cmd_args);
	free(cmd_path);
	printf("execve failed\n");
	exit(1);
}

int	exec_cmd(t_ast *ast, t_data *data, char **envp)
{
	pid_t	pid;
	int		status;

	status = 0;
	if (!ast || !ast->u_ast.cmd.argv || !ast->u_ast.cmd.argv[0])
		return (1);
	pid = fork();
	if (pid == -1)
		error_exit("fork\n", data);
	if (pid == 0)
	{
		open_infile(ast, data);
		// ft_putchar_fd('a', 1);
		open_outfile(ast, data);
		if (ast->u_ast.cmd.infile != -1)
		{
			if (dup2(STDIN_FILENO, ast->u_ast.cmd.infile) == -1)
			{
				close_fds(ast->u_ast.cmd.infile, ast->u_ast.cmd.outfile);
				error_exit("dup2 infile\n", data);
			}
			close(ast->u_ast.cmd.infile);
		}
		if (ast->u_ast.cmd.outfile != -1)
		{
			if (dup2(STDOUT_FILENO, ast->u_ast.cmd.outfile) == -1)
			{
				close_fds(ast->u_ast.cmd.infile, ast->u_ast.cmd.outfile);
				error_exit("dup2 outfile\n", data);
			}
			close(ast->u_ast.cmd.outfile);
		}
		execute(ast->u_ast.cmd.argv, envp);
	}
	else
		waitpid(pid, &status, 0);
	return (WEXITSTATUS(status));
}

