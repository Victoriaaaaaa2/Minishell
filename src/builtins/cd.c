/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:39:09 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/15 11:31:31 by zhwu             ###   ########.fr       */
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

// void	ft_update_path(char *path, t_list *envp_list)
// {
// 	int		i;
// 	char	*tmp;
// 	char	*res;

// 	i = 0;
// 	while (path[i])
// 	{
// 		if (path[i] == '.' && path[i + 1] != '.')
// 		{
// 			tmp = 
// 		}
// 	}
// }


void	ft_update_pwd(t_list *envp_list, t_data *data)
{
	// int		i;
	char	*value;
	t_list	*current;

	// i = 0;
	current = envp_list;
	while (current)
	{
		if (!ft_strncmp(((t_env *)(current->content))->key, "PWD", 4))
		{
			free(((t_env *)(current->content))->value);
			value = getenv("PWD");
			((t_env *)(current->content))->value = ft_strdup(value);
			if (!((t_env *)(current->content))->value)
				error_exit(EXIT_FAILURE, "malloc error", data);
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
	else
	{
		// ft_update_path(argv[1]);
		if (chdir(argv[1]))
		{
			ft_putstr_fd(argv[1], 2);
			perror("No such file or directory");
			return (1);
		}
		else
		{
			ft_update_pwd(envp_list, data);
			return (0);
		}
	}
}
