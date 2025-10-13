/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 16:47:22 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/13 16:56:31 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// move to ft_handle_syntax_error() to reduce nb lines of ft_check_syntax()
static void	ft_print_syntax_error(char *token_name)
{
	ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
	ft_putstr_fd(token_name, 2);
	ft_putendl_fd("'", 2);
}

int	ft_is_pipe_and_or(t_token *token)
{
	if (token->type == PIPE || token->type == AND || token->type == OR)
		return (1);
	else
		return (0);
}

static void	ft_save_heredoc(t_data *data, char *str, t_list **heredocs)
{
	t_list	*new;

	new = malloc(sizeof(t_list));
	if (!new)
		error_exit("ft_save_heredoc: malloc error", data);
	new->content = ft_strdup(str);
	if (!new->content)
		error_exit("ft_save_heredoc: malloc error", data);
	ft_lstadd_back(heredocs, new);
}
/*
 * Syntax error case: This heredoc does not save anywhere the input,
 * since it won't be used afterwards.
 */
static void	ft_get_heredoc(char *delim)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (!ft_strncmp(line, delim, ft_strlen(delim))
			&& (line[ft_strlen(delim)] == '\n'
				|| line[ft_strlen(delim)] == '\0'))
		{
			free(line);
			break ;
		}
		free(line);
	}
}

static void	ft_handle_syntax_error(t_data *data, t_list *heredocs, t_token *err_token)
{
	t_list	*cur;

	cur = heredocs;
	(void)data;
	if (err_token->next && err_token->type == PAREN_OPEN)
		ft_print_syntax_error(err_token->next->name);
	else if (err_token->next)
		ft_print_syntax_error(err_token->name);
	while (cur)
	{
		ft_get_heredoc((char *)(cur->content));
		cur = cur->next;
	}
	if (err_token->next == NULL)
		ft_putstr_fd("minishell: syntax error near unexpected token `newline'\n", 2);
	ft_lstclear(&heredocs, free);
}

// check also if pipe/and/or after PAREN_OPEN and before PAREN_CLOSE
void	ft_check_syntax(t_data *data, t_token *token)
{
	size_t	i;

	t_list *heredocs; // caster le content en char*
	heredocs = NULL;
	i = 0;
	if (!token)
		return ;
	while (token)
	{
		if (ft_is_pipe_and_or(token))
		{
			if (token->next == NULL)
				return(ft_handle_syntax_error(data, heredocs, token));
			token = token->next;
			if (ft_is_pipe_and_or(token) || ft_is_a_redir(token))
				return(ft_handle_syntax_error(data, heredocs, token));
		}
		if (ft_is_a_redir(token))
		{
			if (token->next == NULL)
				return(ft_handle_syntax_error(data, heredocs, token));
			if (token->type == HEREDOC
				&& token->next->type == WORD)
			{
				token = token->next;
				ft_save_heredoc(data, token->name, &heredocs);
				continue ;
			}
			token = token->next;
			if (token->type != WORD)
				return(ft_handle_syntax_error(data, heredocs, token));
		}
		if (token->type == WORD && token->next
			&& token->next->type == PAREN_OPEN)
			return(ft_handle_syntax_error(data, heredocs, token->next));
		token = token->next;
	}
}
