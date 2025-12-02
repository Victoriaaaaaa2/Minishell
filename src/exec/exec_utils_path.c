/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_path.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 13:34:02 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/12/02 11:00:32 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*ft_handle_empty_env_case(t_data *data, bool *path_env_malloced)
{
	char	*cmd_path;

	cmd_path = ft_strdup(".");
	if (!cmd_path)
		ft_exit_msh(EXIT_FAILURE, "ft_get_complete_path: malloc err", data);
	*path_env_malloced = true;
	return (cmd_path);
}

static char	**ft_get_env_paths(t_list *envp_list, t_data *data)
{
	char	**paths;
	char	*path_env;
	t_list	*current;
	bool	path_env_malloced;

	paths = NULL;
	path_env = NULL;
	current = envp_list;
	path_env_malloced = false;
	while (current)
	{
		if (!ft_strncmp("PATH", ((t_env *)(current->cont))->key, 5))
		{
			path_env = ((t_env *)(current->cont))->value;
			break ;
		}
		current = current->next;
	}
	if (!path_env || !path_env[0])
		path_env = ft_handle_empty_env_case(data, &path_env_malloced);
	paths = ft_split(path_env, ':');
	if (!paths)
		ft_exit_msh(EXIT_FAILURE, "ft_get_env_paths: malloc failed", data);
	if (path_env_malloced)
		free(path_env);
	return (paths);
}

static void	ft_complete_path_err_handler(char **paths, char *temp, t_data *data)
{
	if (paths)
		free_split(paths);
	if (temp)
		free(temp);
	ft_exit_msh(EXIT_FAILURE, "ft_get_complete_path: malloc err", data);
}

static char	*ft_get_complete_path(char *cmd, t_list *envp_list, t_data *data)
{
	char	**paths;
	char	*cmd_path;
	char	*temp;
	int		i;

	cmd_path = NULL;
	paths = ft_get_env_paths(envp_list, data);
	// if (!paths)
	// 	return (ft_handle_empty_env_case(data, cmd));
	i = 0;
	while (paths[i])
	{
		temp = ft_strjoin(paths[i], "/");
		if (!temp)
			ft_complete_path_err_handler(paths, temp, data);
		cmd_path = ft_strjoin(temp, cmd);
		if (!cmd_path)
			ft_complete_path_err_handler(paths, temp, data);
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
				return (ft_exit_msh(EXIT_FAILURE,
						"ft_get_cmd_path: malloc failed", data), NULL);
			else
				return (cmd_dup);
		}
		else
			return (NULL);
	}
	else
		return (ft_get_complete_path(cmd, envp_list, data));
}
