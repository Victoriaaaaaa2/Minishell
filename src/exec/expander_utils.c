/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:04:35 by zhwu              #+#    #+#             */
/*   Updated: 2025/12/01 10:52:30 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*ft_strjoin_expand(char *s1, char *s2, t_data *data)
{
	char	*str;

	if (s2 == (char *)1)
		return (s1);
	if (!s2)
	{
		free(s1);
		data->malloc_failed = 1;
		return (NULL);
	}
	if (!s1)
		return (s2);
	str = ft_strjoin(s1, s2);
	if (!str)
		data->malloc_failed = 1;
	free(s1);
	free(s2);
	return (str);
}

bool	is_char_to_expand(char c, bool first_char)
{
	if (first_char)
		return (ft_isalpha(c) || c == '_');
	else
		return (ft_isalnum(c) || c == '_');
}

bool	is_quote(char c)
{
	return (c == '\'' || c == '\"');
}

char	*expand_quotes_inner(char *res, char *to_expand, t_data *data,
		char quote)
{
	int	start;

	start = data->cur;
	while (data->cur != -1 && to_expand[data->cur]
		&& to_expand[data->cur] != quote)
	{
		if (to_expand[data->cur] == '$')
		{
			res = ft_strjoin_expand(res, get_dollar_string(true, to_expand,
						data), data);
			if (data->malloc_failed)
				return (NULL);
			start = data->cur;
		}
		else
		{
			while (to_expand[data->cur] && to_expand[data->cur] != quote
				&& to_expand[data->cur] != '$')
				(data->cur)++;
			if (data->cur != start)
				res = ft_strjoin_expand(res, \
					ft_substr(to_expand, start, data->cur - start), data);
			if (data->malloc_failed)
				return (NULL);
			if (!to_expand[data->cur])
					data->cur = -1;
		}
	}
	return (res);
}

char	*expand_quotes(char *to_expand, t_data *data, char quote, int *to_close)
{
	char	*res;

	(data->cur)++;
	res = NULL;
	res = expand_quotes_inner(res, to_expand, data, quote);
	if (data->malloc_failed)
		return (NULL);
	if (data->cur == -1)
	{
		*to_close = 0;
		if (!res)
			res = ft_strdup("");
		if (!res)
			ft_exit_msh(1, "expand_quotes: malloc failed", data);
		return (res);
	}
	if (to_expand[data->cur])
		(data->cur)++;
	if (!res)
		res = ft_strdup("");
	if (!res)
		ft_exit_msh(1, "expand_quotes: malloc failed", data);
	return (res);
}
