/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 15:23:12 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/08 15:24:49 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	env(t_list *envp)
{
	t_list	*current;

	current = envp;
	while (current)
	{
		ft_putstr_fd(((t_env *)(current->content))->key, 1);
		ft_putchar('=');
		ft_putendl_fd(((t_env *)(current->content))->value, 1);
		current = current->next;
	}
	return (0);
}
