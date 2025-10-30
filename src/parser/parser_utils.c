/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:42:36 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/30 17:48:17 by michel_32        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_is_token_control_operator(t_list *token)
{
	if (((t_token *)(token->cont))->type == PIPE
		|| ((t_token *)(token->cont))->type == AND
		|| ((t_token *)(token->cont))->type == OR
		|| ((t_token *)(token->cont))->type == PAREN_OPEN
		|| ((t_token *)(token->cont))->type == PAREN_CLOSE)
		return (1);
	else
		return (0);
}

int	ft_is_pipe_and_or(t_list *token)
{
	if (((t_token *)(token->cont))->type == PIPE
		|| ((t_token *)(token->cont))->type == AND
		|| ((t_token *)(token->cont))->type == OR)
		return (1);
	else
		return (0);
}

int	ft_is_a_redir(t_list *token)
{
	if (((t_token *)(token->cont))->type == REDIR_IN
		|| ((t_token *)(token->cont))->type == REDIR_OUT
		|| ((t_token *)(token->cont))->type == REDIR_APPEND
		|| ((t_token *)(token->cont))->type == HEREDOC)
		return (1);
	else
		return (0);
}

int	ft_is_a_redir_in(t_list *token)
{
	if (((t_token *)(token->cont))->type == REDIR_IN
		|| ((t_token *)(token->cont))->type == HEREDOC)
		return (1);
	else
		return (0);
}

int	ft_is_a_redir_out(t_list *token)
{
	if (((t_token *)(token->cont))->type == REDIR_OUT
		|| ((t_token *)(token->cont))->type == REDIR_APPEND)
		return (1);
	else
		return (0);
}
