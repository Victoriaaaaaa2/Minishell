/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 16:14:06 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/02 16:29:46 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_operator(char *name)
{
	if (name && (!ft_strncmp(name, "|", 2) || !ft_strncmp(name, "&&", 3)
		|| !ft_strncmp(name, "||", 3) || !ft_strncmp(name, ")", 2)))
		return (1);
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
	t_ast	*ast;

	data = lexer(line);
	data.token = data.token_begin;
	ast = parse_and_or(&data);
	return (ast);
}


