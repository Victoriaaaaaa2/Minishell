/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 16:47:22 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/05 17:26:37 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_check_paren_balance(t_list *token)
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

static int	ft_check_pipe_and_or(t_data *data, t_list *heredocs, t_list *token, int first)
{
	if (ft_is_pipe_and_or(token))
	{
		if (first)
			return (ft_handle_syntax_error(data, heredocs, token), -1);
		if (token->next == NULL)
			return (ft_handle_syntax_error(data, heredocs, token), -1);
		// token = token->next;
		if (ft_is_pipe_and_or(token->next))
			return (ft_handle_syntax_error(data, heredocs, token), -1);
		token = token->next;
	}
	return (0);
}

static int	ft_check_redir(t_data *data, t_list **heredocs, t_list *token)
{
	if (ft_is_a_redir(token))
	{
		if (token->next == NULL)
			return (ft_handle_syntax_error(data, *heredocs, token), -1);
		if (((t_tkn *)(token->cont))->type == HEREDOC
			&& ((t_tkn *)(token->next->cont))->type == WORD)
			ft_save_hdoc(data, ((t_tkn *)(token->next->cont))->name, heredocs);
		// token = token->next; // for the error message: move it at the end of the if loop
		if (((t_tkn *)(token->next->cont))->type != WORD) //token->next here
			return (ft_handle_syntax_error(data, *heredocs, token), -1);
		token = token->next;
	}
	return (0);
}

/*
* Checks for those forbidden cases:
- `ls (cat)`
- `(ls) (cat)`
- `()`
*/
static int	ft_check_parenthesis(t_data *data, t_list **heredocs, t_list *token)
{
	if (((t_tkn *)(token->cont))->type == WORD && token->next
			&& ((t_tkn *)(token->next->cont))->type == PAREN_OPEN)
			return (ft_handle_syntax_error(data, *heredocs, token), -1);
	if (((t_tkn *)(token->cont))->type == PAREN_OPEN && token->next
			&& ((t_tkn *)(token->next->cont))->type == PAREN_CLOSE)
			return (ft_handle_syntax_error(data, *heredocs, token), -1);
	if (((t_tkn *)(token->cont))->type == PAREN_CLOSE && token->next
			&& ((t_tkn *)(token->next->cont))->type == PAREN_OPEN)
			return (ft_handle_syntax_error(data, *heredocs, token), -1);
	return (0);
}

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
		if (ft_check_pipe_and_or(data, heredocs, token, first) == -1)
			return (-1);
		if (ft_check_redir(data, &heredocs, token) == -1)
			return (-1);
		// if (((t_tkn *)(token->cont))->type == WORD && token->next
		// 	&& ((t_tkn *)(token->next->cont))->type == PAREN_OPEN)
		// 	return (ft_handle_syntax_error(data, heredocs, token), -1);
		if (ft_check_parenthesis(data, &heredocs, token) == -1)
			return (-1);
		token = token->next;
		first = 0;
	}
	ft_lstclear(&heredocs, free);
	return (0);
}
