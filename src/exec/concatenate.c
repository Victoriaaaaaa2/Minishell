/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   concatenate.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 20:05:27 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/28 12:06:48 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	single_quotes_concatenate(char *to_expand, t_list **head, t_data *data, int *space_after)
{
	t_list	*cur;
	char	*in_quotes;
	t_list	*new;
	char	*tmp;

	cur = *head;
	in_quotes = get_single_quotes(to_expand, data);
	if (*space_after)
	{
		new = lstnew_and_check(in_quotes, "single_quotes_concatenate: malloc failed", data);
		ft_lstadd_back(head, new);
		*space_after = 0;
	}
	else if (cur)
	{
		while (cur->next)
			cur = cur->next;
		tmp = ft_strjoin((char *)(cur->cont), in_quotes);
		if (!tmp)
		{
			free(in_quotes);
			ft_lstclear(head, free);
			ft_exit_msh(EXIT_FAILURE, "single_quotes_concatenate: malloc failed", data);
		}
		free(cur->cont);
		free(in_quotes);
		cur->cont = tmp;
	}
	else
		*head = lstnew_and_check(in_quotes, "single_quotes_concatenate: malloc failed", data);	
}

void	double_quotes_concatenate(char *to_expand, t_list **head, t_data *data, int *space_after)
{
	t_list	*cur;
	char	*in_quotes;
	t_list	*new;
	char	*tmp;
	int		to_close;

	to_close = 1;
	cur = *head;
	in_quotes = expand_quotes(to_expand, data, '"', &to_close);
	if (*space_after)
	{
		new = lstnew_and_check(in_quotes, "double_quotes_concatenate: malloc failed", data);
		ft_lstadd_back(head, new);
		*space_after = 0;
	}
	else if (cur)
	{
		while (cur->next)
			cur = cur->next;
		tmp = ft_strjoin((char *)(cur->cont), in_quotes);
		if (!tmp)
		{
			free(in_quotes);
			ft_lstclear(head, free);
			ft_exit_msh(EXIT_FAILURE, "double_quotes_concatenate: malloc failed", data);
		}
		free(cur->cont);
		free(in_quotes);
		cur->cont = tmp;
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
	// printf("double_cat:%s\n", (char *)((*head)->cont));
}

t_list	*get_basic(char *to_expand, t_data *data, int *space_before, int *space_after)
{
	t_list	*res;
	char	*basic;
	int		fail;

	fail = 0;
	res = NULL;
	basic = get_basic_string(to_expand, data);
	if (basic && basic[0] == ' ')
		*space_before = 1;
	else
		*space_before = 0;
	if (basic && basic[0] && basic[ft_strlen(basic) - 1] == ' ')
		*space_after = 1;
	else
	*space_after = 0;
	if (basic && basic != (char *)1)
		res = ft_split_expander(basic, &fail); //saving chars after the '$[valid or invalid name]'
	free(basic);
	if (fail)
		*space_before = -1;
	return (res);
}

void	basic_concatenate(t_list *new, t_list **head, t_data *data, int *space_before)
{
	t_list	*cur;
	t_list	*prev;

	if (*space_before)
	{
		ft_lstadd_back(head, new);
		*space_before = 0;
	}
	else if (*head)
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
		if (prev)
			prev->next = new;
		else
			*head = new;
	}
	else
		*head = new;
	// printf("basic_cat:%s\n", (char *)((*head)->cont));
}
