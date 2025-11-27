/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 15:23:12 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/10 18:25:15 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_env_builtin(int argc, t_list *envp)
{
	t_list	*current;

	if (argc != 1)
	{
		write(2, "env: env is with no options or arguments\n", 42);
		return (1);
	}
	current = envp;
	while (current)
	{
		if (((t_env *)(current->cont))->value)
		{
			ft_putstr_fd(((t_env *)(current->cont))->key, 1);
			ft_putchar('=');
			ft_putendl_fd(((t_env *)(current->cont))->value, 1);
		}
		current = current->next;
	}
	return (0);
}
