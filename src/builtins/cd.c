/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:39:09 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/06 20:59:15 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// int	mysh_cd(char **args)
// {
// 	if (!args[1])
// 		perror("Mysh error at cd, lack of args\n");
// 	else
// 	{
// 		if (chdir(args[1]))
// 			perror("Mysh error at chdir\n");
// 	}
// 	return (1);//wrong exit code
// }

// int	mysh_help(char **builtin_cmd)
// {
// 	int	i;

// 	i = 0;
// 	printf("This is Mt's shell\n");
// 	printf("Here are some built in cmd:\n");
// 	while (i < 3)
// 	{
// 		printf("%s\n", builtin_cmd[i]);
// 		i++;
// 	}
// 	return (1);//wrong exit code
// }

char	*ft_getenv(char *env, t_list *envp_list, t_data *data)
{
	t_list	*current;
	char	*res;

	current = envp_list;
	while (current)
	{
		if (!ft_strncmp(((t_env *)(current->cont))->key, env, ft_strlen(env) + 1))
		{
			res = ft_strdup(((t_env *)(current->cont))->value);
			if (!res)
				error_exit(EXIT_FAILURE, "ft_getenv: malloc failed", data);
			return (res);
		}
		current = current->next;
	}
	return (NULL);
}

void	ft_update_pwd(t_list *envp_list, t_data *data)
{
	t_list	*current;

	current = envp_list;
	while (current)
	{
		if (!ft_strncmp(((t_env *)(current->cont))->key, "PWD", 4))
		{
			free(((t_env *)(current->cont))->value);
			((t_env *)(current->cont))->value = NULL;
			((t_env *)(current->cont))->value = getcwd(NULL, 0);
			if (!((t_env *)(current->cont))->value)
				error_exit(EXIT_FAILURE, "ft_update_pwd: malloc failed", data);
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

int	ft_cd(int argc, char **argv, t_list *envp_list, t_data *data)
{
	if (argc != 1 && argc != 2)
	{
		ft_putstr_fd(argv[0], 2);
		ft_putendl_fd(": too many arguments", 2);
		return (1);
	}
	else if (argc == 1)
	{
		ft_putendl_fd(": lack of arguments", 2);
		return (1);
	}
	else if (!argv[1])
	{
		ft_putendl_fd("Minishell: cd : HOME not set", 2);
		return (1);
	}
	else
	{
		if (chdir(argv[1]))
		{
			perror(argv[1]);
			return (1);
		}
		else
		{
			ft_update_oldpwd(envp_list, data);
			ft_update_pwd(envp_list, data);
			return (0);
		}
	}
}
