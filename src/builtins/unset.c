/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Victoria <Victoria@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 17:21:21 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/17 18:20:04 by Victoria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_unset_one_env(t_list **envp_list, char *key)
{
	t_list	*previous;
	t_list	*current;

	previous = NULL;
	current = *envp_list;
	while (current)
	{
		if (!ft_strncmp(key, ((t_env *)(current->cont))->key,
				ft_strlen(key) + 1))
		{
			if (previous)
				previous->next = current->next;
			else
				*envp_list = current->next;
			ft_lstdelone(current, &ft_free_env);
			return ;
		}
		previous = current;
		current = current->next;
	}
}

int	ft_unset_builtin(char **argv, t_list **envp_list, t_data *data)
{
	if (!argv[1])
		return (0);
	argv++;
	while (*argv)
	{
		if (!ft_strcmp(*argv, "OLDPWD"))
			data->oldpwd_unset = 1;
		ft_unset_one_env(envp_list, *argv);
		argv++;
	}
	return (0);
}
