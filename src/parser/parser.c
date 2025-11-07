/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 16:14:06 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/07 14:19:08 by zhwu             ###   ########.fr       */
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
/*
* returns -1 if
*/
t_ast	*parser(t_data *data)
{
	size_t	len;

	len = 0;
	// ft_print_envp_list(data->envp_list);
	if (lexer(data) == -1) //single or double quote not closed
		return (ft_light_clean_up(data), NULL);
	data->token = data->token_begin;
	if (ft_check_parenthesis(data->token) == -1)
		return (ft_light_clean_up(data), NULL);
	if (ft_check_syntax(data, data->token) == -1) //syntax error or no tokens
		return (ft_light_clean_up(data), NULL);
	while (data->token)
	{
		data->token = data->token->next;
		len++;
	}
	// ft_print_envp_list(data->envp_list);
	data->token = data->token_begin;
	data->ast = ft_parse_and_or(data, data->token, len);
	if (data->ast == NULL)
		ft_light_clean_up(data);
	// ft_print_envp_list(data->envp_list);
	return (data->ast);
}


