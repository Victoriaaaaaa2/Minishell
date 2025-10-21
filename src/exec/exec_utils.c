/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 14:59:52 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/21 15:19:02 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	**ft_get_env_paths(t_list *envp_list)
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
		return (NULL);
	paths = ft_split(path_env, ':');
	return (paths);
}

char	*ft_get_complete_path(char *cmd, t_list *envp_list)
{
	char	**paths;
	char	*cmd_path;
	char	*temp;
	int		i;

	paths = ft_get_env_paths(envp_list);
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
// dossier/exec.exe
char	*ft_get_cmd_path(char *cmd, t_list *envp_list)
{
	if (ft_strchr(cmd, '/'))
    {
        if (access(cmd, X_OK) == 0)
            return (ft_strdup(cmd));
        else
            return (NULL);
    }
	else
		return (ft_get_complete_path(cmd, envp_list));
}

void	execute(char **cmd_args, t_list *envp_list, t_data *data)
{
	char	*cmd_path;

	if (!cmd_args || !cmd_args[0])
	{
		ft_clean_up(data);
		exit(0); //original Bash behavior
	}
	cmd_path = ft_get_cmd_path(cmd_args[0], envp_list);
	if (!cmd_path)
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(cmd_args[0], 2);
		ft_putendl_fd(": command not found", 2);
		ft_clean_up(data);
		exit(127);
	}
	execve(cmd_path, cmd_args, ft_list_to_array(envp_list, data));
	free_split(cmd_args);
	free(cmd_path);
	printf("execve failed\n");
	exit(1);
}
