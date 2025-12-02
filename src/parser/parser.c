/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 16:14:06 by zhwu              #+#    #+#             */
/*   Updated: 2025/12/01 15:39:05 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	count_argc(t_data *data)
{
	int		argc;
	t_list	*token;

	argc = 0;
	token = data->token;
	while (token && !ft_is_token_control_operator(token))
	{
		if (ft_is_a_redir(token))
		{
			token = token->next;
			if (token)
				token = token->next;
			continue ;
		}
		argc++;
		token = token->next;
	}
	return (argc);
}

/**
 * Parse input tokens and produce an abstract syntax tree (AST) for the shell.
 *
 * Parses the token stream and builds a hierarchical representation of the
 * command line (commands, arguments, pipelines, redirections, etc.)
 * suitable for execution by the minishell runtime.
 *
 * @param
 *   data - pointer to a t_data instance which contains the token stream and
 *          any parser/lexer state required for parsing.
 *
 * @return
 *   On success, a pointer to the root t_ast node representing the parsed
 *   command structure. On failure (syntax error), returns NULL. Note:
 *   `if (lexer(data) == -1) // single or double quote not closed`
 */
t_ast	*parser(t_data *data)
{
	if (lexer(data) == -1)
		return (ft_light_clean_up(data), NULL);
	data->token = data->token_begin;
	if (ft_check_syntax(data, data->token) == -1)
		return (data->status = 2, ft_light_clean_up(data), NULL);
	data->ast = ft_parse_and_or(data, data->token, ft_lstsize(data->token));
	if (data->ast == NULL)
		ft_light_clean_up(data);
	return (data->ast);
}
