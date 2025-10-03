/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 16:14:06 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/03 15:51:16 by bkaras-g         ###   ########.fr       */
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

int	count_argc(t_data *data)
{
	int		argc;
	t_token	*token;

	argc = 0;
	token = data->token;
	while (token && !is_operator(token->name) && ft_strncmp(token->name, ")", 2))
    {
        if (!ft_strncmp(token->name, ">", 2) || !ft_strncmp(token->name, ">>", 3)
            || !ft_strncmp(token->name, "<", 2) || !ft_strncmp(token->name, "<<", 3))
        {
            token = token->next; //jump the redir sign
            if (token)
				token = token->next; //jump the filename/endsign of heredoc
            else
				error_exit("syntax error near redir\n", data);
			continue;
        }
        argc++;
        token = token->next;
    }
	return (argc);
}

t_ast	*parser(char *line)
{
	t_data	data;

	data = lexer(line);
	data.token = data.token_begin;
	data.ast = parse_and_or(&data);
	return (data.ast);
}


