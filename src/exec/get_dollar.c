/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_dollar.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:27:17 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/23 17:35:46 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_list	*exit_code_expansion(t_data *data)
{
	t_list	*res;
	char	*content;

	content = ft_itoa(data->status);
	if (!content)
		ft_exit_msh(EXIT_FAILURE, "direct_return: malloc failed", data);
	res = ft_lstnew(content);
	if (!res)
	{
		free(content);
		ft_exit_msh(EXIT_FAILURE, "direct_return: malloc failed", data);
	}
	return ((data->cur)++, res);
}

t_list	*direct_return(bool in_quotes, char *to_expand, t_data *data)
{
	// t_list	*res;
	// char	*content;

	if (to_expand[data->cur] == '?') //exit code expansion
		return (exit_code_expansion(data));
	else if (to_expand[data->cur] >= '1' && to_expand[data->cur] <= '9') //char after $ is a num
	{
		(data->cur)++;
		if (data->cur == 2 && !to_expand[data->cur])
			return ((t_list *)1);// env variable not found && it was the only thing in to_expand (e.g. `$inexistant')
		else
			return (dup_lstnew_check("", "direct_return: malloc failed", data));
	}
	else if (to_expand[data->cur] == '0')
		return (dup_lstnew_check("shell-sur-Marne", "direct_return: malloc failed", data));
	else if (!in_quotes && is_quote(to_expand[data->cur]))
		return (dup_lstnew_check("", "direct_return: malloc failed", data));
	else//$ at the end or followed by an invalid char
		return (dup_lstnew_check("$", "direct_return: malloc failed", data));
}

t_list	*replace_dollar_case_oldpwd(char *res, t_data *data)
{
	t_list	*found;
	char	*content;

	if (data->oldpwd)
	{
		content = ft_strdup(data->oldpwd);
		if (!content)
		{
			free(res);
			ft_exit_msh(EXIT_FAILURE, "search_dollar: malloc failed", data);
		}
		found = ft_lstnew(content);
		return (free(res), found);
	}
	else
		return (free(res), (t_list *)1);
}

t_list	*replace_dollar(bool in_quotes, char *res, t_data *data)
{
	t_list	*cur;
	t_list	*found;

	cur = data->envp_list;
	if (!ft_strcmp(res, "OLDPWD") && !data->oldpwd_unset)
		return (replace_dollar_case_oldpwd(res, data));
	while (cur)
	{
		if (!ft_strcmp(res, ((t_env *)cur->cont)->key))
		{
			if (((t_env *)cur->cont)->value == NULL)
				return (free(res), (t_list *)1);
			if (!in_quotes)
				found = ft_split_expander(((t_env *)cur->cont)->value, data);
			else
			{
				found = ft_lstnew(((t_env *)cur->cont)->value);
				if (!found)
				{
					free(res);
					ft_exit_msh(1, "replace_dollar: malloc failed", data);
				}
			}
			return (free(res), found);
		}
		cur = cur->next;
	}
	return (free(res), (t_list *)1);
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
t_list	*get_dollar(bool in_quotes, char *to_expand, t_data *data)
{
	int		start;
	t_list	*res;
	char	*dollar;

	(data->cur)++;
	if (to_expand[data->cur] == '?'
		|| ft_isdigit(to_expand[data->cur])
		|| !is_char_to_expand(to_expand[data->cur], true)
		|| to_expand[data->cur] == '"' || to_expand[data->cur] == '\'')
		return (direct_return(in_quotes, to_expand, data));
	start = data->cur;
	while (is_char_to_expand(to_expand[data->cur], data->cur == start))
		(data->cur)++;
	dollar = ft_substr(to_expand, start, data->cur - start);
	if (!dollar)
		ft_exit_msh(EXIT_FAILURE, "get_dollar: malloc failed", data);
	res = replace_dollar(in_quotes, dollar, data);
	if (res)
		return (res);
	if (to_expand[data->cur] == '\0' && start == 1)
		return (NULL);
	else
	{
		res = dup_lstnew_check("", "get_dollar: malloc failed", data);
		return (res);
	}
}
