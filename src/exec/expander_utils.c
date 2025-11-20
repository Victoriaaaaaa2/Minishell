/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:04:35 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/20 15:05:26 by zhwu             ###   ########.fr       */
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
		ft_exit_msh(EXIT_FAILURE, "expander: malloc failed", data);
	}
	if (!s1)
		return (s2);
	str = ft_strjoin(s1, s2);
	if (!str)
	{
		free(s1);
		free(s2);
		ft_exit_msh(EXIT_FAILURE, "get_dollar: malloc failed", data);
	}
	(free(s1), free(s2));
	return (str);
}

bool	is_char_to_expand(char c, bool first_char)
{
	if (first_char)
		return (ft_isalpha(c) || c == '_');
	else
		return (ft_isalnum(c) || c == '_');
}

bool	is_quotes(char c)
{
	return (c == '\'' || c == '\"');
}

char	*direct_return(bool in_quotes, char *to_expand, t_data *data)
{
	char	*res;

	if (to_expand[data->cur] == '?') //exit code expansion
	{
		res = ft_itoa(data->status);
		if (!res)
			ft_exit_msh(EXIT_FAILURE, "direct_return: malloc failed", data);
		return ((data->cur)++, res);
	}
	else if (ft_isdigit(to_expand[data->cur])) //char after $ is a num
	{
		(data->cur)++;
		if (data->cur == 2 && !to_expand[data->cur])
			return ((char *)1);
		else
			return (ft_strdup_and_check("", "direct_return: malloc failed", data));
	}
	else if (!in_quotes && is_quotes(to_expand[data->cur]))
		return (ft_strdup_and_check("", "direct_return: malloc failed", data));
	else//$ at the end or followed by an invalid char
		return (ft_strdup_and_check("$", "direct_return: malloc failed", data));
}

char	*replace_dollar_case_oldpwd(char *res, t_data *data)
{
	char	*found;

	if (data->oldpwd)
	{
		found = ft_strdup(data->oldpwd);
		if (!found)
		{
			free(res);
			ft_exit_msh(EXIT_FAILURE, "search_dollar: malloc failed", data);
		}
		return (free(res), found);
	}
	else
		return (free(res), (char *)1);	
}
