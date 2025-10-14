/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:42:36 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/14 14:44:09 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_is_token_control_operator(t_token *token)
{
	if (token->type == PIPE || token->type == AND || token->type == OR
		|| token->type == PAREN_OPEN || token->type == PAREN_CLOSE)
		return (1);
	else
		return (0);
}

int	ft_is_pipe_and_or(t_token *token)
{
	if (token->type == PIPE || token->type == AND || token->type == OR)
		return (1);
	else
		return (0);
}

int	ft_is_a_redir(t_token *token)
{
	if (token->type == REDIR_IN || token->type == REDIR_OUT
		|| token->type == REDIR_APPEND || token->type == HEREDOC)
		return (1);
	else
		return (0);
}

int	ft_is_a_redir_in(t_token *token)
{
	if (token->type == REDIR_IN || token->type == HEREDOC)
		return (1);
	else
		return (0);
}

int	ft_is_a_redir_out(t_token *token)
{
	if (token->type == REDIR_OUT || token->type == REDIR_APPEND)
		return (1);
	else
		return (0);
}
