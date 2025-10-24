/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 16:47:22 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/24 18:50:33 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_check_parenthesis(t_list *token)
{
	int	open;
	int	close;

	open = 0;
	close = 0;
	while (token)
	{
		if (((t_token *)(token->content))->type == PAREN_OPEN)
			open++;
		if (((t_token *)(token->content))->type == PAREN_CLOSE)
		{
			close++;
			if (open - close < 0)
				return (ft_putendl_fd("parenthesis not balanced", 2), -1);
		}
		token = token->next;
	}
	if (open != close)
		return (ft_putendl_fd("parenthesis not balanced", 2), -1);
	else
		return (0);
}

/*
* returns -1 if no tokens or if syntax error detected
*/
int	ft_check_syntax(t_data *data, t_list *token)
{
	size_t	first;

	t_list *heredocs; // caster le content en char*
	heredocs = NULL;
	first = 1;
	if (!token)
		return (-1);
	while (token)
	{
		if (ft_is_pipe_and_or(token))
		{
			if (first)
				return(ft_handle_syntax_error(data, heredocs, token), -1);
			if (token->next == NULL)
				return(ft_handle_syntax_error(data, heredocs, token), -1);
			token = token->next;
			if (ft_is_pipe_and_or(token))
				return(ft_handle_syntax_error(data, heredocs, token), -1);
		}
		if (ft_is_a_redir(token))
		{
			if (token->next == NULL)
				return(ft_handle_syntax_error(data, heredocs, token), -1);
			if (((t_token *)(token->content))->type == HEREDOC
				&& ((t_token *)(token->next->content))->type == WORD)
			{
				token = token->next;
				ft_save_heredoc(data, ((t_token *)(token->content))->name, &heredocs);
				continue ;
			}
			token = token->next;
			if (((t_token *)(token->content))->type != WORD)
				return(ft_handle_syntax_error(data, heredocs, token), -1);
		}
		if (((t_token *)(token->content))->type == WORD && token->next
			&& ((t_token *)(token->next->content))->type == PAREN_OPEN)
			return(ft_handle_syntax_error(data, heredocs, token->next), -1);
		token = token->next;
		first = 0;
	}
	ft_lstclear(&heredocs, free);
	return (0);
}
