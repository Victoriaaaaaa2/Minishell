/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Victoria <Victoria@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:39:09 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/18 17:41:33 by Victoria         ###   ########.fr       */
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
			ft_exit_msh(EXIT_FAILURE, "malloc_and_add_env: malloc failed", data);
		}
	}
	else
		value_dup = NULL;
	add_env(&data->envp_list, key_dup, value_dup, data);
}

void	ft_update_pwd(t_list *envp_list, char *str, t_data *data)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (str[0] == '/' && str[1] == '/' && !data->pwd_lost)
	{
		free(data->pwd);
		data->pwd = trim_slash_at_end(str, data);
	}
	else if (!ft_strcmp(str, ".") && !data->pwd_lost)
		;
	else if (!ft_strncmp(data->pwd, "//",
			2) && !ft_strcmp(str, "..") && !data->pwd_lost)
	{
		free(cwd);
		cwd = trim_last_dir(data->pwd, data);
		free(data->pwd);
		data->pwd = cwd;
	}
	else if (!ft_strncmp(data->pwd, "..", 2)
		&& !ft_strcmp(str, "..") && !data->pwd_lost)
	{
		free(cwd);
		cwd = get_new_path(data->pwd, str, data);
		data->pwd = cwd;
	}
	else
	{
		if (!cwd || !is_relative_path(str) || data->pwd_lost)
		{
			free(data->pwd);
			data->pwd = ft_strdup(str);
			if (!data->pwd)
				ft_exit_msh(EXIT_FAILURE, "ft_getenv: malloc failed", data);
		}
		else
		{
			free(data->pwd);
			data->pwd = NULL;
			data->pwd = cwd;
		}
	}
	if (!ft_setenv(&envp_list, "PWD", data->pwd, data))
		malloc_and_add_env("PWD", data->pwd, data);
}

void	ft_update_oldpwd(t_list *envp_list, t_data *data)
{
	free(data->oldpwd);
	data->oldpwd = NULL;
	data->oldpwd = ft_getenv("PWD", envp_list, data);
	ft_setenv(&envp_list, "OLDPWD", data->oldpwd, data);
}

int	fallback_cd(char *argv, t_data *data, t_list *envp_list)
{
	char	*cwd;

    cwd = getcwd(NULL, 0);
	if (!cwd)
		perror("pwd: error retrieving current directory:\
 getcwd: cannot access parent directories");
	if (!chdir(argv))
	{
		ft_update_oldpwd(envp_list, data);
		ft_update_pwd(envp_list, argv, data);
		data->pwd_lost = 0;
		data->oldpwd_unset = 0;
		return (0);
	}
	else
	{
		data->pwd_lost = 1;
		write(2, "Minishell: cd: ", 16);
		perror(argv);
		return (1);
	}

    return (0);
}

int	chdir_and_setenv(char *argv, t_list *envp_list, t_data *data)
{
	// char	*pwd;

	if (data->pwd_lost)
	{
		// pwd = ft_getenv("PWD", envp_list, data);
		// if (pwd && !ft_strcmp(pwd, "."))
		// 	free(pwd);
		// else
			return (fallback_cd(argv, data, envp_list));
	}
	if (!chdir(argv))
	{
		ft_update_oldpwd(envp_list, data);
		ft_update_pwd(envp_list, argv, data);
		data->oldpwd_unset = 0;
		return (0);
	}
	else
	{
		write(2, "Minishell: cd: ", 16);
		perror(argv);
		return (1);
	}
}

int	ft_cd_builtin(int argc, char **argv, t_list *envp_list, t_data *data)
{
	if (argc != 1 && argc != 2)
	{
		ft_putstr_fd(argv[0], 2);
		ft_putendl_fd(": too many arguments", 2);
		return (1);
	}
	else if (!argv[1])
	{
		ft_putstr_fd(argv[0], 2);
		ft_putendl_fd(": lack of arguments", 2);
		return (1);
	}
	else
		return (chdir_and_setenv(argv[1], envp_list, data));
}
