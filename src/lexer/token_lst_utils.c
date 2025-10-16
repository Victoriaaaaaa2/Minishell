/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_lst_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 15:01:12 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/09/30 15:08:24 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int     ft_word_len(t_data *data)
{
    int len;

    len = 0;
	while (data->line[data->cur + len] && !is_meta_char(data->line[data->cur + len]))
	{
		if (data->line[data->cur + len] == '\'')
		{
			len++;
			while(data->line[data->cur + len] && data->line[data->cur + len] != '\'')
				len++;
			if (!data->line[data->cur + len])
				return (ft_putendl_fd("single quote not closed", 2), -1);
		}
		if (data->line[data->cur + len] == '"')
		{
			len++;
			while(data->line[data->cur + len] && data->line[data->cur + len] != '"')
				len++;
			// printf("%s\n", data->line + len);
			if (!data->line[data->cur + len])
				return (ft_putendl_fd("double quote not closed", 2), -1);
		}
		len++;
	}
    return (len);
}

// void	ft_lstadd_back_token(t_token **lst, t_token *new)
// {
// 	t_token	*current;

// 	current = *lst;
// 	if (!current)
// 		*lst = new;
// 	else
// 	{
// 		while (current->next)
// 			current = current->next;
// 		current->next = new;
// 	}
// }

t_token	*ft_new_token(t_data *data)
{
	t_token	*p;

	p = (t_token *)malloc(sizeof(t_token));
	if (!p)
		error_exit("ft_new_token: malloc error", data);
	p->name = ft_substr(data->line, data->cur, 2);
	if (!p->name)
		error_exit("malloc error in ft_new_token", data);
	if (data->line[data->cur] == '&')
		p->type = AND;
	if (data->line[data->cur] == '|')
		p->type = OR;
	if (data->line[data->cur] == '<')
		p->type = HEREDOC;
	if (data->line[data->cur] == '>')
		p->type = REDIR_APPEND;
	// p->part_begin = NULL;
	// p->next = NULL;
	return (p);
}

t_token	*ft_new_metachar_token(t_data *data)
{
	t_token	*token;

	token = (t_token *)malloc(sizeof(t_token));
	if (!token)
		error_exit("ft_new_metachar_token: token malloc error", data);
	token->name = ft_substr(data->line, data->cur, 1);
	if (!token->name)
		error_exit("ft_new_metachar_token: token->name malloc error", data);
	if (data->line[data->cur] == '|')
		token->type = PIPE;
	else if (data->line[data->cur] == '<')
		token->type = REDIR_IN;
	else if (data->line[data->cur] == '>')
		token->type = REDIR_OUT;
	else if (data->line[data->cur] == '(')
		token->type = PAREN_OPEN;
	else if (data->line[data->cur] == ')')
		token->type = PAREN_CLOSE;
	else if (data->line[data->cur] == '&')
		token->type = SINGLE_AND;
	// token->part_begin = NULL;
	// token->next = NULL;
	return (token);
}

t_token	*ft_new_word_token(t_data *data)
{
	t_token	*token;
	int		word_len;

	token = (t_token *)malloc(sizeof(t_token));
	if (!token)
		error_exit("token malloc error", data);
	word_len = ft_word_len(data);
	if (word_len == -1)
		return (NULL);
	token->name = ft_substr(data->line, data->cur, ft_word_len(data));
	data->cur += ft_word_len(data);
	// token->part_begin = data->part_begin;
	// data->part_begin = NULL;
	token->type = WORD;
	// token->next = NULL;
	return (token);
}
