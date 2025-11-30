/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_dollar.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:27:17 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/30 15:19:02 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*ft_strdup_and_check(char *s, char *msg, t_data *data)
{
	char	*res;

	res = ft_strdup(s);
	if (!res)
		ft_exit_msh(1, msg, data);
	return (res);
}

char	*direct_return(bool in_quotes, char *to_expand, t_data *data)
{
	char	*res;

	if (to_expand[data->cur] == '?')
	{
		res = ft_itoa(data->status);
		if (!res)
			ft_exit_msh(EXIT_FAILURE, "direct_return: malloc failed", data);
		return ((data->cur)++, res);
	}
	else if (to_expand[data->cur] >= '1' && to_expand[data->cur] <= '9')
	{
		(data->cur)++;
		if (data->cur == 2 && !to_expand[data->cur])
			return ((char *)1);
		else
			return (ft_strdup_and_check("", "direct_r: malloc failed", data));
	}
	else if (to_expand[data->cur] == '0')
		return (ft_strdup_and_check("shell-sur-Marne", \
			"direct_r: malloc failed", data));
	else if (!in_quotes && is_quote(to_expand[data->cur]))
		return (ft_strdup_and_check("", "direct_r: malloc failed", data));
	else
		return (ft_strdup_and_check("$", "direct_r: malloc failed", data));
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

char	*replace_dollar(char *res, t_data *data)
{
	char	*found;
	t_list	*cur;

	cur = data->envp_list;
	if (!ft_strcmp(res, "OLDPWD") && !data->oldpwd_unset)
		return (replace_dollar_case_oldpwd(res, data));
	while (cur)
	{
		if (!ft_strcmp(res, ((t_env *)cur->cont)->key))
		{
			if (((t_env *)cur->cont)->value == NULL)
				return (free(res), (char *)1);
			found = ft_strdup(((t_env *)cur->cont)->value);
			if (!found)
			{
				free(res);
				ft_exit_msh(EXIT_FAILURE, "search_dollar: malloc failed", data);
			}
			return (free(res), found);
		}
		cur = cur->next;
	}
	return (free(res), (char *)1);
}

char	*get_dollar_string(bool in_quotes, char *to_expand, t_data *data)
{
	int		start;
	char	*res;

	(data->cur)++;
	if (to_expand[data->cur] == '?'
		|| ft_isdigit(to_expand[data->cur])
		|| !is_char_to_expand(to_expand[data->cur], true)
		|| to_expand[data->cur] == '"' || to_expand[data->cur] == '\'')
		return (direct_return(in_quotes, to_expand, data));
	start = data->cur;
	while (is_char_to_expand(to_expand[data->cur], data->cur == start))
		(data->cur)++;
	res = ft_substr(to_expand, start, data->cur - start);
	if (!res)
		ft_exit_msh(EXIT_FAILURE, "get_dollar: malloc failed", data);
	res = replace_dollar(res, data);
	if (res != (char *)1)
		return (res);
	if (to_expand[data->cur] == '\0' && start == 1)
		return (NULL);
	else
	{
		res = ft_strdup_and_check("", "get_dollar: malloc failed", data);
		return (res);
	}
}
