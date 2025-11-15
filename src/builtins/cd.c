/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Victoria <Victoria@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:39:09 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/15 14:00:02 by Victoria         ###   ########.fr       */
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
		if (!ft_strncmp(((t_env *)(current->cont))->key, env, ft_strlen(env)
				+ 1))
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

int	is_relative_path(char *path)
{
	if (path[0] == '/')
		return (0);
	return (1);
}

char	*get_new_path(char *pwd, char *argv, t_data *data)
{
	char	*new;
	char	*cwd;

	if (!pwd)
	{
		cwd = getcwd(NULL, 0);
		if (!cwd)
			return (NULL);
		else
		{
			pwd = ft_strdup("PWD");
			if (!pwd)
				ft_exit_msh(EXIT_FAILURE, "get_new_path: malloc failed", data);
			return(add_env(&data->envp_list, pwd, cwd, data), cwd);
		}
	}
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

void	ft_update_pwd(t_list *envp_list, char *argv, t_data *data)
{
	t_list	*current;
	char	*cwd;

	current = envp_list;
	cwd = getcwd(NULL, 0);
	if (cwd)
		data->pwd_lost = 0;
	else
		data->pwd_lost = 1;
	while (current)
	{
		if (!ft_strncmp(((t_env *)(current->cont))->key, "PWD", 4))
		{
			if (!ft_strcmp(argv, ".") && !data->pwd_lost)
				;
			else if (!ft_strncmp(((t_env *)(current->cont))->value, "..", 2))
			{
				//concatenate
				if (cwd)
					free(cwd);
				cwd = get_new_path(((t_env *)(current->cont))->value, argv, data);
				// free(((t_env *)(current->cont))->value);
				// ((t_env *)(current->cont))->value = NULL;
				((t_env *)(current->cont))->value = cwd;
			}
			else
			{
				if (!cwd)
				{
					free(((t_env *)(current->cont))->value);
					((t_env *)(current->cont))->value = ft_strdup(argv);
					if (!((t_env *)(current->cont))->value)
						ft_exit_msh(EXIT_FAILURE, "ft_getenv: malloc failed", data);
				}
				else
				{
					free(((t_env *)(current->cont))->value);
					((t_env *)(current->cont))->value = NULL;
					((t_env *)(current->cont))->value = cwd;
				}
			}
		}
		current = current->next;
	}
}

void	ft_update_oldpwd(t_list *envp_list, t_data *data)
{
	t_list	*current;

	current = envp_list;
	while (current)
	{
		if (!ft_strncmp(((t_env *)(current->cont))->key, "OLDPWD", 7))
		{
			free(((t_env *)(current->cont))->value);
			((t_env *)(current->cont))->value = NULL;
			((t_env *)(current->cont))->value = ft_getenv("PWD", envp_list, data);
		}
		current = current->next;
	}
}

int	fallback_cd(char *argv, t_data *data, t_list *envp_list)
{
	char	*cwd;

    chdir(argv);
    cwd = getcwd(NULL, 0);
    if (!cwd)
    {
        perror("chdir: error retrieving current directory: getcwd");
        return (1);
    }
    free(cwd);
    ft_update_oldpwd(envp_list, data);
    ft_update_pwd(envp_list, cwd, data);
    return (0);
}

int	chdir_and_setenv(char *argv, t_list *envp_list, t_data *data)
{
	char	*pwd;
	char	*new_path;
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		data->pwd_lost = 1;
	else
		free(cwd);
	if (data->pwd_lost)
		return (fallback_cd(argv, data, envp_list));	
	pwd = ft_getenv("PWD", envp_list, data);
	new_path = get_new_path(pwd, argv, data);
	if (!chdir(new_path))
	{
		free(new_path);
		ft_update_oldpwd(envp_list, data);
		ft_update_pwd(envp_list, argv, data);
		return (0);
	}
	else
	{
		free(new_path);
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
