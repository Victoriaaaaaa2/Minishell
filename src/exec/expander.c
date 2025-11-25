/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Victoria <Victoria@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:15:24 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/25 23:39:47 by Victoria         ###   ########.fr       */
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

void	single_quotes_concatenate(char *to_expand, t_list **head, t_data *data)
{
	t_list	*new;
	t_list	*cur;
	char	*in_quotes;

	cur = *head;
	in_quotes = get_single_quotes(to_expand, data);
	if (cur)
	{
		while (cur->next)
			cur = cur->next;
		cur->cont = ft_strjoin_expand((char *)(cur->cont), in_quotes, data);
	}
	else
	{
		new = lstnew_and_check(in_quotes, "expand: malloc failed", data);	
		ft_lstadd_back(head, new);
	}	
}

void	double_quotes_concatenate(char *to_expand, t_list **head, t_data *data)
{
	t_list	*new;
	t_list	*cur;
	char	*in_quotes;

	cur = *head;
	in_quotes = expand_quotes(to_expand, data, '"');
	if (cur)
	{
		while (cur->next)
			cur = cur->next;
		cur->cont = ft_strjoin_expand((char *)(cur->cont), in_quotes, data);
	}
	else
	{
		new = lstnew_and_check(in_quotes, "expand: malloc failed", data);	
		ft_lstadd_back(head, new);
	}
}

void	basic_concatenate(char *to_expand, t_list **head, t_data *data)
{
	t_list	*new;

	new = get_basic(to_expand, data);
	if (!new)
		return ;
	if (*head && ft_lstsize(*head) == 1 && ft_lstsize(new) == 1)
	{
		(*head)->cont = ft_strjoin_expand((char *)((*head)->cont), ft_strdup((char *)(new->cont)), data);
		ft_lstdelone(new, free);
	}
	else
		ft_lstadd_back(head, new);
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



