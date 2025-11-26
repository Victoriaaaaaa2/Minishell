/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   concatenate.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 20:05:27 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/26 17:05:12 by zhwu             ###   ########.fr       */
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

t_list	*get_basic(char *to_expand, t_data *data, int *space_before, int *space_after)
{
	t_list	*res;
	char	*basic;

	res = NULL;
	basic = get_basic_string(to_expand, data);
	if (basic && basic[0] == ' ')
		*space_before = 1;
	if (basic && basic[ft_strlen(basic) - 1] == ' ')
		*space_after = 1;
	if (basic && basic != (char *)1)
		res = ft_split_expander(basic, data); //saving chars after the '$[valid or invalid name]'
	free(basic);
	return (res);
}

void	basic_concatenate(t_list *new, t_list **head, t_data *data)
{
	t_list	*cur;
	t_list	*prev;
	t_list	*next;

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
