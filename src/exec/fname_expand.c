/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fname_expand.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 15:51:01 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/28 12:08:23 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	trim_cards(t_list **cards, char *str)
{
	t_list	*previous;
	t_list	*current;

	previous = NULL;
	current = *cards;
	while (current)
	{
		if (!ft_strnstr(((char *)(current->cont)), str,
				ft_strlen((char *)(current->cont)) + 1))
		{
			if (previous)
				previous->next = current->next;
			else
				*cards = current->next;
			ft_lstdelone(current, free);
		}
		previous = current;
		current = current->next;
	}
}

t_list	*expand_fname_wildcard(char *to_expand, t_data *data)
{
	t_list	*head;
	t_list	*new;
	char	*str;
	char	*in_quotes;
	t_list	*cards;
	int		space_before;
	int		space_after;
	int		to_close;

	to_close = 1;
	data->cur = 0;
	head = NULL;
	str = NULL;
	space_before = 0;
	space_after = 0;
	cards = collecte_cards(data);
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
		{
			in_quotes = get_single_quotes(to_expand, data);
			str = ft_strjoin_expand(str, in_quotes, data);
			new = lstnew_and_check(in_quotes, "expand: malloc failed", data);
			ft_lstadd_back(&head, new);
		}
		else if (to_expand[data->cur] == '\"')
		{
			in_quotes = expand_quotes(to_expand, data, '"', &to_close);
			str = ft_strjoin_expand(str, in_quotes, data);
			new = lstnew_and_check(in_quotes, "expand: malloc failed", data);
			ft_lstadd_back(&head, new);
		}
		else
		{
			if (str)
				trim_cards(&cards, str);
			new = get_basic(to_expand, data, &space_before, &space_after);
			if (!new)
				return (new);
			ft_lstadd_back(&head, new);
		}
	}
	return (head);
}

char	*expand_fname(char *to_expand, t_data *data)
{
	char	*expanded;
	t_list	*new;
	int		size;

	new = expand(to_expand, data);
	if (!new)
	{
		printf("Minishell: %s: ", to_expand);
		ft_exit_msh(1, "ambiguous redirect", data);
	}
	size = ft_lstsize(new);
	if (size != 1)
	{
		ft_lstclear(&new, free);
		printf("Minishell: %s: ", to_expand);
		ft_exit_msh(1, "ambiguous redirect", data);
	}
	expanded = ft_strdup((char *)(new->cont));
	if (!expanded)
	{
		ft_lstclear(&new, free);
		ft_exit_msh(1, "expand_fname: malloc failed", data);
	}
	return (expanded);
}
