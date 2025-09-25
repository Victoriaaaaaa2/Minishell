/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 11:53:58 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/25 19:29:04 by zhwu             ###   ########.fr       */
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

void	execute(char *argv, char **envp)
{
	char	**cmd_args;
	char	*cmd_path;

	if (!argv || !argv[0])
		exit(127);
	cmd_args = ft_split(argv, ' ');
	if (!cmd_args)
	{
		printf("split\n");
		exit(1);
	}
	if (!cmd_args[0])
	{
		free_split(cmd_args);
		exit(EXIT_FAILURE);
	}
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
