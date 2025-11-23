/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hdoc_get_dollar.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 17:23:24 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/23 20:01:43 by zhwu             ###   ########.fr       */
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

char	*hdoc_direct_return(bool in_quotes, char *to_expand, t_data *data)
{
	char	*res;

	if (to_expand[data->cur] == '?') //exit code expansion
	{
		res = ft_itoa(data->status);
		if (!res)
			ft_exit_msh(EXIT_FAILURE, "direct_return: malloc failed", data);
		return ((data->cur)++, res);
	}
	else if (to_expand[data->cur] >= '1' && to_expand[data->cur] <= '9') //char after $ is a num
	{
		(data->cur)++;
		if (data->cur == 2 && !to_expand[data->cur])
			return ((char *)1);// env variable not found && it was the only thing in to_expand (e.g. `$inexistant')
		else
			return (ft_strdup_and_check("", "direct_return: malloc failed", data));
	}
	else if (to_expand[data->cur] == '0')
		return (ft_strdup_and_check("shell-sur-Marne", "direct_return: malloc failed", data));
	else if (!in_quotes && is_quote(to_expand[data->cur]))
		return (ft_strdup_and_check("", "direct_return: malloc failed", data));
	else//$ at the end or followed by an invalid char
		return (ft_strdup_and_check("$", "direct_return: malloc failed", data));
}

char	*hdoc_replace_dollar_case_oldpwd(char *res, t_data *data)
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

char	*hdoc_replace_dollar(char *res, t_data *data)
{
	char	*found;
	t_list	*cur;

	cur = data->envp_list;
	if (!ft_strcmp(res, "OLDPWD") && !data->oldpwd_unset)
		return (hdoc_replace_dollar_case_oldpwd(res, data));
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

/*
* gets the var name to expand after the $ (stored in res) and compares it to the keys
* of the envp_list.
*
* @return
- the exit code if "$?"

- ft_strdup("$") if spaces after the '$' or nothing after the '$'

- 1 if to_expand only contains one '$' followed by an env var to expand or not,
	and it was not found if expandable (e.g. `$inexistant')

- ft_strdup("") if '$' expansion fail like last one, but there are chars before and/or after

- if found, the expanded value corresponding of the environment variable
*
*/
char	*get_dollar_string(bool in_quotes, char *to_expand, t_data *data)
{
	int		start;
	char	*res;

	(data->cur)++;
	if (to_expand[data->cur] == '?'
		|| ft_isdigit(to_expand[data->cur])
		|| !is_char_to_expand(to_expand[data->cur], true)
		|| to_expand[data->cur] == '"' || to_expand[data->cur] == '\'')
		return (hdoc_direct_return(in_quotes, to_expand, data));
	start = data->cur;
	while (is_char_to_expand(to_expand[data->cur], data->cur == start))
		(data->cur)++;
	res = ft_substr(to_expand, start, data->cur - start);
	if (!res)
		ft_exit_msh(EXIT_FAILURE, "get_dollar: malloc failed", data);
	res = hdoc_replace_dollar(res, data);
	if (res)
		return (res);
	if (to_expand[data->cur] == '\0' && start == 1)
		return (NULL);
	else
	{
		res = ft_strdup_and_check("", "get_dollar: malloc failed", data);
		return (res);
	}
}
