/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar_Ben.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 11:09:05 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/03 14:48:11 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_save_cmds(t_data *data)
{
	t_cmd	*cmd;
}

void	ft_save_redirs(t_data *data, t_cmd *cmd)
{
	t_token	*token;

	token = data->token_begin;
	while (token && !ft_is_control_operator(token))
	{
		while (token && !ft_is_a_redir(token))
			token = token->next;
		if (token && (!token->next || token->next->type != WORD))
			ft_handle_syntax_error(token); // need an intermediate function
		// before error_exit() to generate a personalized message
		// example: bash: syntax error near unexpected token `|'
		ft_new_redirection(data, token, cmd); //check if redir_in or redir_out
		//in ft_new_redirection()
		token = token->next;
		token = token->next; // two times to avoid the <W> after the <R>
	}
}

void	ft_new_redirection(t_data *data, t_token *token, t_cmd *cmd)
{
	t_list	*redir_list;
	t_redir	*redir;

	redir = malloc(sizeof(t_redir));
	if (!redir)
		error_exit("ft_new_redirection: redir malloc failed", data);
	redir->target = ft_strdup(token->next->name);
	//or directly = token->next->name ? not dangerous ?
	if (!redir->target)
		error_exit("ft_new_redirection: redir->target malloc failed", data);
	if (token->type == REDIR_IN)
		redir->redir_type = R_IN;
	if (token->type == REDIR_OUT)
		redir->redir_type = R_OUT;
	if (token->type == REDIR_APPEND)
		redir->redir_type = R_APPEND;
	if (token->type == HEREDOC)
	{
		redir->redir_type = R_HEREDOC;
		//ft_open_heredoc() ? need to do it even if syntax errors after so it
		//makes sense
	}

	redir_list = ft_lstnew((t_redir *)redir);
	ft_lstadd_back(&cmd->redirs_in, redir_list);
}

int	ft_is_token_control_operator(t_token *token)
{
	if (token->type == PIPE || token->type == AND || token->type == OR
		|| token->type == PAREN_OPEN || token->type == PAREN_CLOSE)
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
