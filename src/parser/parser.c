/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 16:14:06 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/14 14:43:04 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	count_argc(t_data *data)
{
	int		argc;
	t_token	*token;

	argc = 0;
	token = data->token;
	while (token && !ft_is_token_control_operator(token))
    {
        if (ft_is_a_redir(token))
        {
            token = token->next; //jump the redir sign
            if (token)
				token = token->next; //jump the filename/endsign of heredoc
            // else
			// 	error_exit("syntax error near redir\n", data);
			continue;
        }
        argc++;
        token = token->next;
    }
	return (argc);
}

t_ast	*parser(char *line, t_data *data)
{
	size_t	len;

	len = 0;
	lexer(line, data);
	if (!data->line) //single or double quote not closed (and parenthesis ?)
		return (NULL);
	data->token = data->token_begin;
	ft_check_syntax(data, data->token);
	while (data->token)
	{
		data->token = data->token->next;
		len++;
	}
	data->token = data->token_begin;
	data->ast = ft_parse_and_or(data, data->token, len);
	return (data->ast);
}


