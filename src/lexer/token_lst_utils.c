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

static int	ft_word_len(t_data *d)
{
	int	len;

	len = 0;
	while (d->line[d->cur + len] && (is_single_and(d->line, d->cur + len)
			|| !is_meta_char(d->line[d->cur + len])))
	{
		if (d->line[d->cur + len] == '\'')
		{
			len++;
			while (d->line[d->cur + len] && d->line[d->cur + len] != '\'')
				len++;
			if (!d->line[d->cur + len])
				return (ft_putendl_fd("single quote not closed", 2), -1);
		}
		if (d->line[d->cur + len] == '"')
		{
			len++;
			while (d->line[d->cur + len] && d->line[d->cur + len] != '"')
				len++;
			if (!d->line[d->cur + len])
				return (ft_putendl_fd("double quote not closed", 2), -1);
		}
		len++;
	}
	return (len);
}

t_tkn	*ft_new_token(t_data *data)
{
	t_tkn	*p;

	p = (t_tkn *)malloc(sizeof(t_tkn));
	if (!p)
		ft_exit_msh(EXIT_FAILURE, "ft_new_token: malloc error", data);
	p->name = ft_substr(data->line, data->cur, 2);
	if (!p->name)
	{
		free(p);
		ft_exit_msh(EXIT_FAILURE, "ft_new_token: malloc error", data);
	}
	if (data->line[data->cur] == '&')
		p->type = AND;
	if (data->line[data->cur] == '|')
		p->type = OR;
	if (data->line[data->cur] == '<')
		p->type = HEREDOC;
	if (data->line[data->cur] == '>')
		p->type = REDIR_APPEND;
	return (p);
}

t_tkn	*ft_new_metachar_token(t_data *data)
{
	t_tkn	*token;

	token = (t_tkn *)malloc(sizeof(t_tkn));
	if (!token)
		ft_exit_msh(EXIT_FAILURE, "ft_new_metachar_token: malloc error",
			data);
	token->name = ft_substr(data->line, data->cur, 1);
	if (!token->name)
	{
		free(token);
		ft_exit_msh(EXIT_FAILURE, "ft_new_metachar_token: malloc error", data);
	}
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
	return (token);
}

void	ft_lstnew_token(t_data *data, t_tkn *new)
{
	data->token = ft_lstnew(new);
	if (!data->token)
	{
		ft_free_token(new);
		ft_exit_msh(EXIT_FAILURE, "ft_lstnew_token: malloc error", data);
	}
	ft_lstadd_back(&data->token_begin, data->token);
}

t_tkn	*ft_new_word_token(t_data *data)
{
	t_tkn	*token;
	int		word_len;

	token = (t_tkn *)malloc(sizeof(t_tkn));
	if (!token)
		ft_exit_msh(EXIT_FAILURE, "ft_new_word_token: malloc error", data);
	word_len = ft_word_len(data);
	if (word_len == -1)
		return (free(token), NULL);
	token->name = ft_substr(data->line, data->cur, word_len);
	if (!token->name)
	{
		free(token);
		ft_exit_msh(EXIT_FAILURE, "ft_new_word_token: malloc error", data);
	}
	data->cur += word_len;
	token->type = WORD;
	return (token);
}
