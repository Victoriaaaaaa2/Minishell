/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:39:09 by zhwu              #+#    #+#             */
/*   Updated: 2025/12/01 15:08:10 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	normal_update_pwd(char *cwd, char *str, t_data *data)
{
	if (!cwd || !is_relative_path(str) || data->pwd_lost)
	{
		free(cwd);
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

void	ft_update_pwd(t_list *envp_list, char *str, t_data *data)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!ft_strcmp(str, ".") && !data->pwd_lost)
		free(cwd);
	else if (!ft_strncmp(data->pwd, "..", 2) && !ft_strcmp(str, "..")
		&& !data->pwd_lost)
	{
		free(cwd);
		cwd = get_new_path(data->pwd, str, data);
		data->pwd = cwd;
	}
	else
		normal_update_pwd(cwd, str, data);
	if (!ft_setenv(&envp_list, "PWD", data->pwd, data))
	{
		free(cwd);
		malloc_and_add_env("PWD", data->pwd, data);
	}
}

int	fallback_cd(char *pwd, char *argv, t_data *data, t_list *envp_list)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		perror("pwd: error retrieving current directory:\
 getcwd: cannot access parent directories");
	if (!chdir(argv))
	{
		free(data->oldpwd);
		data->oldpwd = pwd;
		ft_setenv(&envp_list, "OLDPWD", data->oldpwd, data);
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
}

int	chdir_and_setenv(char *argv, t_list *envp_list, t_data *data)
{
	char	*cwd;
	char	*pwd;

	cwd = getcwd(NULL, 0);
	pwd = ft_getenv("PWD", envp_list, data);
	if (data->pwd_lost)
		return (free(cwd), fallback_cd(pwd, argv, data, envp_list));
	if ((!cwd && !ft_strcmp(argv, ".") && ft_strcmp(pwd, ".")) || chdir(argv))
	{
		write(2, "Minishell: cd: ", 16);
		perror(argv);
		return (free(cwd), free(pwd), 1);
	}
	else
	{
		free(data->oldpwd);
		data->oldpwd = pwd;
		ft_setenv(&envp_list, "OLDPWD", data->oldpwd, data);
		ft_update_pwd(envp_list, argv, data);
		data->oldpwd_unset = 0;
		return (free(cwd), 0);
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
