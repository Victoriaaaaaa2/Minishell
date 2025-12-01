/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   concatenate.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 20:05:27 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/28 16:09:33 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	quote_concatenate(t_list **head, char *in_quotes, t_data *data)
{
	t_list	*cur;
	char	*tmp;

	cur = *head;
	while (cur->next)
		cur = cur->next;
	tmp = ft_strjoin((char *)(cur->cont), in_quotes);
	if (!tmp)
	{
		free(in_quotes);
		ft_lstclear(head, free);
		ft_exit_msh(EXIT_FAILURE, "concatenate: malloc failed", data);
	}
	free(cur->cont);
	free(in_quotes);
	cur->cont = tmp;
}

void	single_quotes_cat(char *s, t_list **head, t_data *data, int *sp_after)
{
	char	*in_quotes;
	t_list	*new;

	in_quotes = get_single_quotes(s, data);
	if (*sp_after)
	{
		new = lstnew_and_check(in_quotes, "single_cat: malloc failed", data);
		ft_lstadd_back(head, new);
		*sp_after = 0;
	}
	else if (*head)
		quote_concatenate(head, in_quotes, data);
	else
		*head = lstnew_and_check(in_quotes, "single_cat: malloc failed", data);
}

void	double_quotes_cat(char *s, t_list **head, t_data *data, int *sp_after)
{
	char	*in_quotes;
	t_list	*new;
	int		to_close;

	to_close = 1;
	in_quotes = expand_quotes(s, data, '"', &to_close);
	if (*sp_after)
	{
		new = lstnew_and_check(in_quotes, "double_cat: malloc failed", data);
		ft_lstadd_back(head, new);
		*sp_after = 0;
	}
	else if (*head)
		quote_concatenate(head, in_quotes, data);
	else
	{
		*head = ft_lstnew(in_quotes);
		if (!(*head))
		{
			free(in_quotes);
			ft_exit_msh(1, "single_cat", data);
		}
	}
}

void	basic_cat(t_list *new, t_list **head, t_data *data)
{
	t_list	*cur;
	t_list	*prev;

	cur = *head;
	prev = NULL;
	while (cur->next)
	{
		prev = cur;
		cur = cur->next;
	}
	new->cont = ft_strjoin_expand((char *)(cur->cont), \
		(char *)(new->cont), data);
	free(cur);
	if (prev)
		prev->next = new;
	else
		*head = new;
}

void	b_cat(t_list *new, t_list **head, t_data *data, int *sp_before)
{
	if (*sp_before)
	{
		ft_lstadd_back(head, new);
		*sp_before = 0;
	}
	else if (*head)
		basic_cat(new, head, data);
	else
		*head = new;
}
