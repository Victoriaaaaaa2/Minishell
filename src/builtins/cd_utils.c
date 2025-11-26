/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 17:28:47 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/26 17:28:48 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*ft_getenv(char *env, t_list *envp_list, t_data *data)
{
	t_list	*current;
	char	*res;

	current = envp_list;
	while (current)
	{
		if (!ft_strcmp(((t_env *)(current->cont))->key, env))
		{
			res = ft_strdup(((t_env *)(current->cont))->value);
			if (!res)
				ft_exit_msh(EXIT_FAILURE, "ft_getenv: malloc failed", data);
			return (res);
		}
		current = current->next;
	}
	return (NULL);
}

int	ft_setenv(t_list **envp_list, char *key, char *value, t_data *data)
{
	t_list	*current;
	char	*new_value;

	current = *envp_list;
	while (current)
	{
		if (!ft_strcmp(((t_env *)(current->cont))->key, key))
		{
			free(((t_env *)(current->cont))->value);
			if (value)
			{
				new_value = ft_strdup(value);
				if (!new_value)
					ft_exit_msh(EXIT_FAILURE, "ft_setenv: malloc failed", data);
				((t_env *)(current->cont))->value = new_value;
			}
			else
				((t_env *)(current->cont))->value = NULL;
			return (1);
		}
		current = current->next;
	}
	return (0);
}

int	is_relative_path(char *path)
{
	if (path[0] == '/')
		return (0);
	return (1);
}

char	*get_new_path(char *pwd, char *argv, t_data *data)
{
	char	*new;

	new = ft_strjoin(pwd, "/");
	free(pwd);
	if (!new)
		ft_exit_msh(EXIT_FAILURE, "relative_to_absolute: malloc failed", data);
	pwd = new;
	new = ft_strjoin(pwd, argv);
	free(pwd);
	if (!new)
		ft_exit_msh(EXIT_FAILURE, "relative_to_absolute: malloc failed", data);
	return (new);
}

void	malloc_and_add_env(char *key, char *value, t_data *data)
{
	char	*key_dup;
	char	*value_dup;

	key_dup = ft_strdup(key);
	if (!key_dup)
		ft_exit_msh(EXIT_FAILURE, "malloc_and_add_env: malloc failed", data);
	if (value)
	{
		value_dup = ft_strdup(value);
		if (!value_dup)
		{
			free(key_dup);
			ft_exit_msh(EXIT_FAILURE, "malloc_and_add_env: malloc failed",
				data);
		}
	}
	else
		value_dup = NULL;
	add_env(&data->envp_list, key_dup, value_dup, data);
}
