/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:15:24 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/26 10:24:32 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_single_quotes(char *to_expand, t_data *data)
{
	int		start;
	char	*res;

	(data->cur)++;
	start = data->cur;
	while (to_expand[data->cur] != '\'')
		(data->cur)++;
	res = ft_substr(to_expand, start, data->cur - start);
	if (!res)
		ft_exit_msh(EXIT_FAILURE, "get_single_quotes: malloc failed", data);
	if (to_expand[data->cur])
		(data->cur)++;
	return (res);
}

char	*expand_string(char *to_expand, t_data *data)
{
	char	*str;
	char	*tmp;

	data->cur = 0;
	str = NULL;
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
			str = ft_strjoin_expand(str, get_single_quotes(to_expand, data),
					data);
		else if (to_expand[data->cur] == '\"')
			str = ft_strjoin_expand(str, expand_quotes(to_expand, data, '"'),
					data);
		else
		{
			tmp = get_basic_string(to_expand, data);
			if (!tmp)
				return (tmp);
			str = ft_strjoin_expand(str, tmp, data);
		}
	}
	return (str);
}

static void	ft_init_vars(t_data *data, t_list **head, char **str)
{
	data->cur = 0;
	*head = NULL;
	*str = NULL;
}

t_list	*expand(char *to_exp, t_data *data)
{
	t_list	*head;
	t_list	*new;
	char	*str;

	ft_init_vars(data, &head, &str);
	while (to_exp[data->cur])
	{
		if (to_exp[data->cur] == '\'')
		{
			str = ft_strjoin_expand(str, get_single_quotes(to_exp, data), data);
			new = lstnew_and_check(str, "expand: malloc failed", data);
		}
		else if (to_exp[data->cur] == '\"')
		{
			str = ft_strjoin_expand(str, expand_quotes(to_exp, data, '"'),
					data);
			new = lstnew_and_check(str, "expand: malloc failed", data);
		}
		else
			new = get_basic(to_exp, data);
		if (!new)
			return (new);
		ft_lstadd_back(&head, new);
	}
	return (head);
}
