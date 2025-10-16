/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:42:36 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/15 13:36:02 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_is_token_control_operator(t_list *token)
{
	if (((t_token *)(token->content))->type == PIPE
		|| ((t_token *)(token->content))->type == AND
		|| ((t_token *)(token->content))->type == OR
		|| ((t_token *)(token->content))->type == PAREN_OPEN
		|| ((t_token *)(token->content))->type == PAREN_CLOSE)
		return (1);
	else
		return (0);
}

int	ft_is_pipe_and_or(t_list *token)
{
	if (((t_token *)(token->content))->type == PIPE
		|| ((t_token *)(token->content))->type == AND
		|| ((t_token *)(token->content))->type == OR)
		return (1);
	else
		return (0);
}

int	ft_is_a_redir(t_list *token)
{
	if (((t_token *)(token->content))->type == REDIR_IN
		|| ((t_token *)(token->content))->type == REDIR_OUT
		|| ((t_token *)(token->content))->type == REDIR_APPEND
		|| ((t_token *)(token->content))->type == HEREDOC)
		return (1);
	else
		return (0);
}

int	ft_is_a_redir_in(t_list *token)
{
	if (((t_token *)(token->content))->type == REDIR_IN
		|| ((t_token *)(token->content))->type == HEREDOC)
		return (1);
	else
		return (0);
}

int	ft_is_a_redir_out(t_list *token)
{
	if (((t_token *)(token->content))->type == REDIR_OUT
		|| ((t_token *)(token->content))->type == REDIR_APPEND)
		return (1);
	else
		return (0);
}
