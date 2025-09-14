/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:39:09 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/14 21:01:25 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	mysh_cd(char **args)
{
	if (!args[1])
		perror("Mysh error at cd, lack of args\n");
	else
	{
		if (chdir(args[1]))
			perror("Mysh error at chdir\n");
	}
	return (1);
}

int	mysh_help(char **builtin_cmd)
{
	int	i;

	i = 0;
	printf("This is Mt's shell\n");
	printf("Here are some built in cmd:\n");
	while (i < 3)
	{
		printf("%s\n", builtin_cmd[i]);
		i++;
	}
	return (1);
}
