/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 16:14:06 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/29 21:13:27 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_ast	*parser(char *line)
{
	t_data	data;
	t_ast	*ast;

	data = lexer(line);
	data.token = data.token_begin;
	ast = parse_and_or(&data);
	return (ast);
}

t_ast	*parse_and_or(t_data *data)
{
	t_ast	*left;
	char	*op;
	t_ast	*right;

	left = parse_pipeline(data);
	while (data->token && (!strcmp((data->token)->name, "&&")
		|| !strcmp((data->token)->name, "||")))
	{
		op = (data->token)->name;
		data->token = (data->token)->next;
		right = parse_pipeline(data);
		if (!ft_strncmp(op, "&&", 3))
			left = new_op_node(NODE_AND, left, right, data);
		else
			left = new_op_node(NODE_OR, left, right, data);
	}
	return (left);
}

t_ast	*parse_pipeline(t_data *data)
{
	t_ast	*left;
	t_ast	*right;

	left = parse_command(data);
	while (data->token && !strcmp((data->token)->name, "|"))
	{
		data->token = (data->token)->next;
		right = parse_command(data);
		left = new_op_node(NODE_PIPE, left, right, data);
	}
	return (left);
}

t_ast	*parse_command(t_data *data)
{
	if (!data->token)
		return (NULL);

	// group with parentheses
    if (!strcmp((data->token)->name, "("))
		return (group(data));

	// simple command
	return (cmd_node_ast(data));
}
