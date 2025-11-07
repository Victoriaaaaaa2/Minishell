/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 17:21:21 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/07 14:24:34 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_unset_builtin(char **argv, t_list **envp_list)
{
	t_list	*previous;
	t_list	*current;
	char	*key;

	if (!argv[1])
		return (0);
	argv++;
	while (*argv)
	{
		previous = NULL;
		current = *envp_list;
		while (current)
		{
			key = ((t_env *)(current->cont))->key;
			if (!ft_strncmp(*argv, key, ft_strlen(*argv) + 1))
			{
				if (previous)
					previous->next = current->next;
				else
					*envp_list = current->next;
				ft_lstdelone(current, &ft_free_env);
				break;
			}
			previous = current;
			current = current->next;
		}
		argv++;
	}
	return (0);
}
