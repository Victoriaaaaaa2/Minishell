/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fname_expand.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 15:51:01 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/25 15:51:33 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_list	*expand_fname_to_list(char *to_expand, t_data *data)
{
	t_list	*head;
	t_list	*new;
	char	*str;
	int		size;

	data->cur = 0;
	head = NULL;
	str = NULL;
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
		{
			str = ft_strjoin_expand(str, get_single_quotes(to_expand, data), data);
			new = lstnew_and_check(str, "expand: malloc failed", data);
			ft_lstadd_back(&head, new);
		}
		else if (to_expand[data->cur] == '\"')
		{
			str = ft_strjoin_expand(str, expand_quotes(to_expand, data, '"'), data);
			new = lstnew_and_check(str, "expand: malloc failed", data);
			ft_lstadd_back(&head, new);
		}
		else
		{
			new = get_basic(to_expand, data);
			if (!new)
				return (new);
			size = ft_lstsize(new);
			if (size != 1)
			{
				ft_lstclear(&head, free);
				printf("Minishell: %s: ", to_expand);
				ft_exit_msh(1, "ambiguous redirect", data);
			}
			ft_lstadd_back(&head, new);
		}
	}
	return (head);
}
