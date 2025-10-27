/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: Invalid date        by                   #+#    #+#             */
/*   Updated: 2025/10/25 16:10:55 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../includes/minishell.h"

char	**ft_get_env_paths(char *cmd, t_list *envp_list, t_data *data)
{
	char	**paths;
	char	*path_env;
	t_list	*current;

	paths = NULL;
	path_env = NULL;
	current = envp_list;
	while (current)
	{
		if (!ft_strncmp("PATH", ((t_env *)(current->content))->key, 5))
		{
			path_env = ((t_env *)(current->content))->value;
			break ;
		}
	// printf("get_env\n");
		
		current = current->next;
	}
	if (!path_env)
	{
		write(2, cmd, ft_strlen(cmd));
		write(2, ": No such file or directory\n", 28);
		ft_clean_up(data);
		exit(127);
	}
	paths = ft_split(path_env, ':');
	if (!paths)
		error_exit("ft_get_env_paths: malloc failed", data);
	return (paths);
}

char	*ft_get_complete_path(char *cmd, t_list *envp_list, t_data *data)
{
	char	**paths;
	char	*cmd_path;
	char	*temp;
	int		i;

	paths = ft_get_env_paths(cmd, envp_list, data);
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		temp = ft_strjoin(paths[i], "/");
		if (!temp)
			error_exit("ft_get_complete_path: malloc failed", data);
		cmd_path = ft_strjoin(temp, cmd);
		if (!cmd_path)
			error_exit("ft_get_complete_path: malloc failed", data);
		free(temp);
		if (access(cmd_path, X_OK) == 0)
			return (free_split(paths), cmd_path);
		free(cmd_path);
		i++;
	}
	return (free_split(paths), NULL);
}

char	*ft_get_cmd_path(char *cmd, t_list *envp_list, t_data *data)
{
	char	*cmd_dup;

	if (ft_strchr(cmd, '/'))
    {
        if (access(cmd, X_OK) == 0)
		{
			cmd_dup = ft_strdup(cmd);
			if (!cmd_dup)
				return (error_exit("ft_get_cmd_path: malloc failed", data), NULL);
			else
            	return (cmd_dup);
		}
        else
            return (NULL); //catch is a dir here ?
    }
	else
		return (ft_get_complete_path(cmd, envp_list, data));
}

void	execute(char **cmd_args, t_list *envp_list, t_data *data)
{
	char	*cmd_path;

	if (!cmd_args || !cmd_args[0])
	{
		ft_clean_up(data);
		exit(0); //original Bash behavior
	}
	cmd_path = ft_get_cmd_path(cmd_args[0], envp_list, data);
	if (!cmd_path && errno == ENOENT)
	{
		write(2, "Command not found!\n", 19);
		ft_clean_up(data);
		exit(127);
	}
	else if (!cmd_path && errno == EACCES)
	{
		write(2, "Permission denied\n", 18);
		ft_clean_up(data);
		exit(126);
	}
	execve(cmd_path, cmd_args, ft_list_to_array(envp_list, data));
	free(cmd_path);
	ft_clean_up(data);
	printf("execve failed\n");
	exit(1);
}


