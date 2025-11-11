/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:39:09 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/11 21:13:45 by zhwu             ###   ########.fr       */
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

void	ft_update_pwd(t_list *envp_list, char *argv, t_data *data)
{
	t_list	*current;
	char	*cwd;

	current = envp_list;
	cwd = getcwd(NULL, 0);
	if (!cwd)
		perror("chdir: error retrieving current directory:\
 getcwd: cannot access parent directories: ");
	while (current)
	{
		if (!ft_strncmp(((t_env *)(current->cont))->key, "PWD", 4))
		{
			if (!ft_strncmp(((t_env *)(current->cont))->value, "..", 2))
			{
				if (cwd)
					free(cwd);
				cwd = ft_strjoin(((t_env *)(current->cont))->value, "/");
				free(((t_env *)(current->cont))->value);
				((t_env *)(current->cont))->value = NULL;
				if (!cwd)
					ft_exit_msh(EXIT_FAILURE, "ft_getenv: malloc failed", data);
				((t_env *)(current->cont))->value = ft_strjoin(cwd, argv);
				free(cwd);
				if (!((t_env *)(current->cont))->value)
					ft_exit_msh(EXIT_FAILURE, "ft_getenv: malloc failed", data);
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
	// char	*cwd;

	current = envp_list;
// 	cwd = getcwd(NULL, 0);
// 	if (!cwd && !ft_strcmp(argv, ".."))
// 		perror("chdir: error retrieving current directory:\
//  getcwd: cannot access parent directories: ");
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

int	ft_cd_builtin(int argc, char **argv, t_list *envp_list, t_data *data)
{
	if (argc != 1 && argc != 2)
	{
		ft_putstr_fd(argv[0], 2);
		ft_putendl_fd(": too many arguments", 2);
		return (1);
	}
	else if (argc == 1)
	{
		ft_putstr_fd(argv[0], 2);
		ft_putendl_fd(": lack of arguments", 2);
		return (1);
	}
	else if (!argv[1])
		return (1);
	else
	{
		ft_update_oldpwd(envp_list, data);
		if (chdir(argv[1]))
		{
			perror("Minishell: cd");
			return (1);
		}
		else
		{
			ft_update_pwd(envp_list, argv[1], data);
			return (0);
		}
	}
}
