/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: Invalid date        by                   #+#    #+#             */
/*   Updated: 2025/10/28 12:24:27 by bkaras-g         ###   ########.fr       */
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
		cmd_dup = ft_strdup(cmd);
		if (!cmd_dup)
			return (error_exit("ft_get_cmd_path: malloc failed", data), NULL);
		else
			return (cmd_dup);
    }
	else
	{
		cmd_dup = ft_get_complete_path(cmd, envp_list, data);
		if (!cmd_dup)
		{
			cmd_dup = ft_strdup(cmd);
			if (!cmd_dup)
				return (error_exit("ft_get_cmd_path: malloc failed", data), NULL);
			else
				return (cmd_dup);	
		}
		return (cmd_dup);
	}
}

void	ft_handle_exec_error(t_data *data, char *cmd_path, char **envp_array)
{
	free(cmd_path);
	if (envp_array)
		free_split(envp_array);
	ft_clean_up(data);
	if (errno == ENOENT)
	{
		write(2, "Command not found!\n", 19);
		exit(127);
	}
	else if (errno == EACCES)
	{
		write(2, "Permission denied\n", 18);
		exit(126);
	}
	else if (errno == EISDIR)
	{
		write(2, "Is a directory\n", 16);
		exit(126);
	}
	else
	{
		printf("execve failed\n");
		exit(1);
	}	
}

void	execute(char **cmd_args, t_list *envp_list, t_data *data)
{
	char	*cmd_path;
	char	**envp_array;
	struct stat	st;

	if (!cmd_args || !cmd_args[0])
	{
		ft_clean_up(data);
		exit(0); //original Bash behavior
	}
	envp_array = NULL;
	cmd_path = ft_get_cmd_path(cmd_args[0], envp_list, data);
	if (stat(cmd_path, &st) == 0 && S_ISDIR(st.st_mode))
    {
        errno = EISDIR;
        ft_handle_exec_error(data, cmd_path, envp_array);
    }
	envp_array = ft_list_to_array(envp_list, data);
	if (!envp_array)
		error_exit("execute: malloc failed", data);
	execve(cmd_path, cmd_args, envp_array);
	ft_handle_exec_error(data, cmd_path, envp_array);
}


