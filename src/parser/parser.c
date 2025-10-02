/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 16:14:06 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/02 15:33:41 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_operator(char *name)
{
	if (name && (!strcmp(name,"|") || !strcmp(name,"&&")
		|| !strcmp(name,"||") || !strcmp(name,")")))
		return (1);
	return (0);
}

int	count_argc(t_data *data)
{
	int		argc;
	t_token	*token;

	argc = 0;
	token = data->token;
	while (token && !is_operator(token->name) && strcmp(token->name, ")") != 0)
    {
        if (!strcmp(token->name, ">") || !strcmp(token->name, ">>")
            || !strcmp(token->name, "<") || !strcmp(token->name, "<<"))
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
	t_ast	*ast;

	data = lexer(line);
	data.token = data.token_begin;
	ast = parse_and_or(&data);
	return (ast);
}


