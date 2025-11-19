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

char	*trim_last_dir(char *path, t_data *data)
{
	int		i;
	char	*res;

	i = ft_strlen(path) - 1;
	while (i >= 0 && path[i] != '/')
		i--;
	if (i <= 0)
	{
		res = ft_strdup("/");
		if (!res)
			ft_exit_msh(EXIT_FAILURE, "trim_last_dir: malloc failed", data);
	}
	else if (i >= 1 && path[i - 1] == '/')
	{
		res = ft_substr(path, 0, i + 1);
		if (!res)
			ft_exit_msh(EXIT_FAILURE, "trim_last_dir: malloc failed", data);
	}
	else
	{
		res = ft_substr(path, 0, i);
		if (!res)
			ft_exit_msh(EXIT_FAILURE, "trim_last_dir: malloc failed", data);
	}
	return (res);
}

char	*trim_slash_at_end(char *path, t_data *data)
{
	int		i;
	char	*res;

	i = ft_strlen(path) - 1;
	while (i > 0 && path[i] == '/')
		i--;
	res = ft_substr(path, 0, i + 1);
	if (!res)
		ft_exit_msh(EXIT_FAILURE, "trim_slash_at_end: malloc failed", data);
	return (res);
}
