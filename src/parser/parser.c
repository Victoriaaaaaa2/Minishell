/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 16:14:06 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/05 16:49:04 by bkaras-g         ###   ########.fr       */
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
            token = token->next; //jump the redir sign
            if (token)
				token = token->next; //jump the filename/endsign of heredoc
            // else
			// 	ft_exit_msh(EXIT_FAILURE, "syntax error near redir", data);
			continue;
        }
        argc++;
        token = token->next;
    }
	return (argc);
}

t_ast	*parser(t_data *data)
{
	if (lexer(data) == -1) //single or double quote not closed
		return (ft_light_clean_up(data), NULL);
	data->token = data->token_begin;
	if (ft_check_paren_balance(data->token) == -1)
		return (ft_light_clean_up(data), NULL);
	if (ft_check_syntax(data, data->token) == -1) //syntax error or no tokens
		return (ft_light_clean_up(data), NULL);
	data->ast = ft_parse_and_or(data, data->token, ft_lstsize(data->token));
	if (data->ast == NULL)
		ft_light_clean_up(data);
	return (data->ast);
}


