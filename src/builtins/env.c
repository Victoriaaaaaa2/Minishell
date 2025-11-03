/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 15:23:12 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/30 17:48:17 by michel_32        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_env(t_list *envp)
{
	t_list	*current;

	current = envp;
	while (current)
	{
		ft_putstr_fd(((t_env *)(current->cont))->key, 1);
		ft_putchar('=');
		ft_putendl_fd(((t_env *)(current->cont))->value, 1);
		current = current->next;
	}
	return (0);
}
