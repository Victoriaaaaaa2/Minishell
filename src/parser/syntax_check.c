/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 16:47:22 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/31 11:27:27 by michel_32        ###   ########.fr       */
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
		if (((t_tkn *)(token->cont))->type == PAREN_OPEN)
			open++;
		if (((t_tkn *)(token->cont))->type == PAREN_CLOSE)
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

static int	ft_check_pipe_and_or(t_list *token, int first)
{
	if (ft_is_pipe_and_or(token))
	{
		if (first)
			return (-1);
		if (token->next == NULL)
			return (-1);
		token = token->next;
		if (ft_is_pipe_and_or(token))
			return (-1);
	}
	return (0);
}

// static int	ft_check_redir(t_data *data, t_list *heredocs, t_list *token)
// {
// 	if (token->next == NULL)
// 		return (ft_handle_syntax_error(data, heredocs, token), -1);
// 	if (((t_tkn *)(token->cont))->type == HEREDOC
// 		&& ((t_tkn *)(token->next->cont))->type == WORD)
// 	{
// 		token = token->next;
// 		ft_save_hdoc(data, ((t_tkn *)(token->cont))->name, &heredocs);
// 		continue ;
// 	}
// 	token = token->next;
// 	if (((t_tkn *)(token->cont))->type != WORD)
// 		return (ft_handle_syntax_error(data, heredocs, token), -1);
// }

/*
 * Checks if the input cmd line respects Bash syntax.
 * @param *token the list of input tokens
 * @param *data the structure linking to all minishell's data
 *
 * @return 0 on success, or -1 if no tokens or if syntax error detected
 */
int	ft_check_syntax(t_data *data, t_list *token)
{
	size_t	first;
	t_list	*heredocs;

	heredocs = NULL;
	first = 1;
	if (!token)
		return (-1);
	while (token)
	{
		if (ft_check_pipe_and_or(token, first) == -1)
			return (ft_handle_syntax_error(data, heredocs, token), -1);
		if (ft_is_a_redir(token))
		{
			if (token->next == NULL)
				return (ft_handle_syntax_error(data, heredocs, token), -1);
			if (((t_tkn *)(token->cont))->type == HEREDOC
				&& ((t_tkn *)(token->next->cont))->type == WORD)
				ft_save_hdoc(data, ((t_tkn *)(token->next->cont))->name,
					&heredocs);
			token = token->next;
			if (((t_tkn *)(token->cont))->type != WORD)
				return (ft_handle_syntax_error(data, heredocs, token), -1);
		}
		if (((t_tkn *)(token->cont))->type == WORD && token->next
			&& ((t_tkn *)(token->next->cont))->type == PAREN_OPEN)
			return (ft_handle_syntax_error(data, heredocs, token->next), -1);
		token = token->next;
		first = 0;
	}
	ft_lstclear(&heredocs, free);
	return (0);
}
