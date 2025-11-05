/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 15:23:12 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/04 13:31:52 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_env_builtin(t_list *envp)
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
