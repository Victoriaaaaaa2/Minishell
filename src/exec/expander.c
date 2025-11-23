/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:15:24 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/23 19:44:28 by zhwu             ###   ########.fr       */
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

t_list	*get_basic(char *to_expand, t_data *data)
{
	int		start;
	char	*content;
	t_list	*res;
	t_list	*dollar;
	t_list	*new;

	start = data->cur;
	res = NULL;
	while (to_expand[data->cur] && is_quote(to_expand[data->cur]) == false)
	{
		if (to_expand[data->cur] == '$')
		{
			before_dollar(&res, start, to_expand, data);
			dollar = get_dollar(false, to_expand, data);
			ft_lstadd_back(&res, dollar);
			start = data->cur;
		}
		else
			(data->cur)++;
	}
	content = ft_substr(to_expand, start, data->cur - start);
	if (!content)
	{
		ft_lstclear(&res, free);
		ft_exit_msh(1, "get_basic: malloc failed", data);
	}
	new = lstnew_and_check(content, "get_basic: malloc failed", data); //saving chars after the '$[valid or invalid name]'
	ft_lstadd_back(&res, new);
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
			str = ft_strjoin_expand(str, get_single_quotes(to_expand, data), data);
		else if (to_expand[data->cur] == '\"')
			str = ft_strjoin_expand(str, expand_quotes(to_expand, data, '"'), data);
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
	char	*str;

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
			ft_lstadd_back(&head, new);
		}
	}
	return (head);
}

// char	*expansion_test(char *str, t_data *data) {
// 	str = expand(str, data);
// 	if (str == NULL)
// 		return (0); // error
// 	else if (str == (char *)1)	// if str == 1 -> invalid argv[i] (e.g `$inexistant')
// 		return ft_strdup("[invalid]");
// 	else
// 		return (str);
// }

// int	ft_expansion(t_cmd *cmd, t_data *data)
// {
// 	char	*expanded;
// 	int	j;
// 	int	i;

// 	i = 0;
// 	j = 0;
// 	while (cmd->argv[i])
// 	{
// 		expanded = expand(cmd->argv[i], data);
// 		free(cmd->argv[i]);
// 		cmd->argv[i] = NULL;
// 		if (expanded == NULL)
// 			return (0); // error
// 		else if (expanded != (char *)1)	// if expanded == 1 -> invalid argv[i] (e.g `$inexistant')
// 			cmd->argv[j++] = expanded;
// 		++i;
// 	}
// 	return (1);
// }



