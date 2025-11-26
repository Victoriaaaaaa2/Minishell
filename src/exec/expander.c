/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:15:24 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/26 15:20:53 by zhwu             ###   ########.fr       */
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

t_list	*get_basic(char *to_expand, t_data *data)
{
	t_list	*res;
	char	*basic;

	res = NULL;
	basic = get_basic_string(to_expand, data);
	if (basic && basic != (char *)1)
		res = ft_split_expander(basic, data); //saving chars after the '$[valid or invalid name]'
	free(basic);
	// ft_wildcard(&res, data);
	return (res);
}

/*
return values :
		NULL:			an allocation failed
		1:				to_expand was only containing one '$' followed by an env var to expand,
						and it was not found (e.g. `$inexistant')
		anything else:	the function successfully expanded to_expand
*/
t_list	*expand(char *to_expand, t_data *data)
{
	t_list	*head;

	data->cur = 0;
	head = NULL;
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
			single_quotes_concatenate(to_expand, &head, data);
		else if (to_expand[data->cur] == '\"')
			double_quotes_concatenate(to_expand, &head, data);
		else
			basic_concatenate(to_expand, &head, data);
	}
	return (head);
}
