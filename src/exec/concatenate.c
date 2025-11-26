/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   concatenate.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 20:05:27 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/26 15:02:13 by zhwu             ###   ########.fr       */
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

	new = get_basic(to_expand, data);
	if (!new)
		return ;
	if (*head && ft_lstsize(*head) == 1 && ft_lstsize(new) == 1)
	{
		(*head)->cont = ft_strjoin_expand((char *)((*head)->cont), ft_strdup((char *)(new->cont)), data);
		ft_lstdelone(new, free);
	}
	else
		ft_lstadd_back(head, new);
}


