/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_basic.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 20:05:27 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/24 11:27:37 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	before_dollar(t_list **res, int start, char *to_expand, t_data *data)
{
	char	*content;
	t_list	*new;

	if (start < data->cur) //saving chars before the '$'
	{
		content = ft_substr(to_expand, start, data->cur - start);
		if (!content)
		{
			ft_lstclear(res, free);
			ft_exit_msh(1, "get_basic: malloc failed", data);
		}
		new = lstnew_and_check(content, "get_basic: malloc failed", data);
		ft_lstadd_back(res, new);
	}
}

void	after_dollar(t_list **res, int start, char *to_expand, t_data *data)
{
	char	*content;
	t_list	*new;

	content = ft_substr(to_expand, start, data->cur - start);
	if (!content)
	{
		ft_lstclear(res, free);
		ft_exit_msh(1, "get_basic: malloc failed", data);
	}
	new = lstnew_and_check(content, "get_basic: malloc failed", data); //saving chars after the '$[valid or invalid name]'
	ft_lstadd_back(res, new);
}

t_list	*get_basic(char *to_expand, t_data *data)
{
	int		start;
	t_list	*res;
	t_list	*dollar;
	// t_list	*cards;

	// cards = collecte_cards(data);
	start = data->cur;
	res = NULL;
	while (to_expand[data->cur] && is_quote(to_expand[data->cur]) == false)
	{
		if (to_expand[data->cur] == '$')
		{
			before_dollar(&res, start, to_expand, data);
			dollar = get_dollar(false, to_expand, data);
			if (dollar != (t_list *)1)
				ft_lstadd_back(&res, dollar);
			start = data->cur;
		}
		else
			(data->cur)++;
	}
	after_dollar(&res, start, to_expand, data);
	return (res);
}
