/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 14:51:39 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/11 20:23:06 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_pwd_builtin(void)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		perror("pwd: error retrieving current directory:\
 getcwd: cannot access parent directories");
	else
	{
		ft_putendl_fd(cwd, 1);
		free(cwd);
	}
	return (0);
}

// int	ft_pwd_builtin(t_list *envp_list, t_data *data)
// {
// 	char	*cwd;
// 	char	*pwd;
// 	char	*oldpwd;
// 	// char	*tmp;

// 	pwd = ft_getenv("PWD", envp_list, data);
// 	oldpwd = ft_getenv("OLDPWD", envp_list, data);
// 	cwd = getcwd(NULL, 0);
// 	if (!cwd)
// 	{
// 		if (!oldpwd)
// 			perror("pwd: error retrieving current directory:\
//  getcwd: cannot access parent directories");
// 		perror("pwd: error retrieving current directory:\
//  getcwd: cannot access parent directories");
// 		return (1);
// 	}
// 	if (pwd && oldpwd)
// 	{
// 		ft_putendl_fd(pwd, 1);
// 		free(pwd);
// 		free(cwd);
// 	}
// 	// tmp = ft_strjoin(pwd, "/");
// 	// if (!tmp)
// 	// 	ft_exit_msh(1, "ft_pwd_builtin: malloc failed", data);
// 	// free(pwd);
// 	// pwd = ft_strjoin(tmp, oldpwd);
// 	// if (!pwd)
// 	// 	ft_exit_msh(1, "ft_pwd_builtin: malloc failed", data);
// 	return (0);
// }
