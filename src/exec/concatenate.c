/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   concatenate.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 20:05:27 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/26 16:46:11 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	single_quotes_concatenate(char *to_expand, t_list **head, t_data *data)
{
	t_list	*cur;
	char	*in_quotes;

	cur = *head;
	in_quotes = get_single_quotes(to_expand, data);
	if (cur)
	{
		while (cur->next)
			cur = cur->next;
		cur->cont = ft_strjoin_expand((char *)(cur->cont), in_quotes, data);
	}
	else
	{
		*head = ft_lstnew(in_quotes);
		if (!(*head))
		{
			free(in_quotes);
			ft_exit_msh(1, "single_quotes_concatenate", data);
		}
	}	
}

void	double_quotes_concatenate(char *to_expand, t_list **head, t_data *data)
{
	t_list	*cur;
	char	*in_quotes;

	cur = *head;
	in_quotes = expand_quotes(to_expand, data, '"');
	if (cur)
	{
		while (cur->next)
			cur = cur->next;
		cur->cont = ft_strjoin_expand((char *)(cur->cont), in_quotes, data);
	}
	else
	{
		*head = ft_lstnew(in_quotes);
		if (!(*head))
		{
			free(in_quotes);
			ft_exit_msh(1, "single_quotes_concatenate", data);
		}
	}
}

void	basic_concatenate(char *to_expand, t_list **head, t_data *data)
{
	t_list	*new;
	t_list	*cur;
	t_list	*prev;
	t_list	*next;

	new = get_basic(to_expand, data);
	if (!new)
		return ;
	if (*head && ft_lstsize(*head) == 1)
	{
		next = new->next;
		(*head)->cont = ft_strjoin_expand((char *)((*head)->cont), ft_strdup((char *)(new->cont)), data);
		ft_lstdelone(new, free);
		(*head)->next = next;
	}
	else if (*head && ft_lstsize(*head) > 1)
	{
		cur = *head;
		prev = NULL;
		while (cur->next)
		{
			prev = cur;
			cur = cur->next;
		}
		new->cont = ft_strjoin_expand((char *)(cur->cont), (char *)(new->cont), data);
		free(cur);
		prev->next = new;
	}
	else if (!(*head))
		*head = new;
}

// void	ft_unset_one_env(t_list **envp_list, char *key)
// {
// 	t_list	*previous;
// 	t_list	*current;

// 	previous = NULL;
// 	current = *envp_list;
// 	while (current)
// 	{
// 		if (!ft_strncmp(key, ((t_env *)(current->cont))->key,
// 				ft_strlen(key) + 1))
// 		{
// 			if (previous)
// 				previous->next = current->next;
// 			else
// 				*envp_list = current->next;
// 			ft_lstdelone(current, &ft_free_env);
// 			return ;
// 		}
// 		previous = current;
// 		current = current->next;
// 	}
// }
