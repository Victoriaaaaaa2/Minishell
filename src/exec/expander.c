/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:15:24 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/28 16:56:52 by zhwu             ###   ########.fr       */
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
	int		to_close;

	to_close = 1;
	data->cur = 0;
	str = NULL;
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
			str = ft_strjoin_expand(str, get_single_quotes(to_expand, data),
					data);
		else if (to_expand[data->cur] == '\"')
			str = ft_strjoin_expand(str, \
				expand_quotes(to_expand, data, '"', &to_close), data);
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

t_list	*get_basic(char *to_expand, t_data *data, int *sp_before, int *sp_after)
{
	t_list	*res;
	char	*basic;
	int		fail;

	fail = 0;
	res = NULL;
	basic = get_basic_string(to_expand, data);
	if (basic && basic[0] == ' ')
		*sp_before = 1;
	else
		*sp_before = 0;
	if (basic && basic[0] && basic[ft_strlen(basic) - 1] == ' ')
		*sp_after = 1;
	else
	*sp_after = 0;
	if (basic && basic != (char *)1)
		res = ft_split_expander(basic, &fail);
	free(basic);
	if (fail)
		*sp_before = -1;
	return (res);
}

static void	quotes_cat(char *s, t_list **head, t_data *data, int *sp_after)
{
	if (s[data->cur] == '\'')
		single_quotes_cat(s, &head, data, &sp_after);
	else if (s[data->cur] == '\"')
		double_quotes_cat(s, &head, data, &sp_after);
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
	t_list	*new;
	int		sp_before;
	int		sp_after;

	data->cur = 0;
	head = NULL;
	sp_before = 0;
	sp_after = 0;
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '"' || to_expand[data->cur] == '\'')
			quotes_cat(to_expand, head, data, &sp_after);
		else
		{
			new = get_basic(to_expand, data, &sp_before, &sp_after);
			if (sp_before == -1)
			{
				ft_lstclear(&head, free);
			}
			if (!new)
				return (NULL);
			b_cat(new, &head, data, &sp_before);
		}
	}
	return (head);
}
