/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 14:51:39 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/20 12:13:01 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	fallback_and_getcwd_fail(char *cwd, char *pwd, t_data *data)
{
	if (data->pwd_lost)
		perror("pwd: error retrieving current directory:\
 getcwd: cannot access parent directories");
	else
		data->pwd_lost = 1;
	if (!cwd)
		perror("pwd: error retrieving current directory:\
 getcwd: cannot access parent directories");
	free(pwd);
	return (1);
}

int	ft_pwd_builtin(t_data *data)
{
	char	*cwd;
	char	*pwd;

	cwd = getcwd(NULL, 0);
	if (cwd)
	{
		free(data->pwd);
		data->pwd = cwd;
	}
	pwd = ft_getenv("PWD", data->envp_list, data);
	if (pwd && ((pwd[0] == '/' && pwd[1] == '/')
		|| !ft_strcmp(pwd, ".")
		|| (pwd[0] != '/' && ft_strchr(pwd, '/'))))
	{
		ft_putendl_fd(pwd, 1);
		return (free(pwd), 0);
	}
	else if (cwd)
	{
		ft_putendl_fd(cwd, 1);
		data->pwd_lost = 0;
		return (free(pwd), 0);
	}
	else
		return (fallback_and_getcwd_fail(cwd, pwd, data));
}
