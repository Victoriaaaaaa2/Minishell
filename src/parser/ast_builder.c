/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_builder.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 21:21:27 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/06 18:48:01 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_ast	*parse_and_or(t_data *data)
{
	t_ast	*left;
	char	*op;
	t_ast	*right;

	left = parse_pipeline(data);
	if (!left)
		return (NULL);
	while (data->token && (!ft_strncmp((data->token)->name, "&&", 3)
		|| !ft_strncmp((data->token)->name, "||", 3)))
	{
		op = (data->token)->name;
		data->token = (data->token)->next;//jump and/or
		right = parse_pipeline(data);
		if (!right)
		{
			printf("syntax error near %s\n", op);
			return (left);
		}
		if (!ft_strncmp(op, "&&", 3))
			left = new_op_node(NODE_AND, left, right, data);//post_order
		else
			left = new_op_node(NODE_OR, left, right, data);//post_order
	}
	return (left);
}

t_ast	*parse_pipeline(t_data *data)
{
	t_ast	*left;
	t_ast	*right;

	left = parse_command(data);
	if (!left)
		return (NULL);
	while (data->token && !ft_strncmp((data->token)->name, "|", 2))
	{
		data->token = (data->token)->next;//jump pipe
		right = parse_command(data);
		if (!right)
		{
			printf("syntax error near '|'\n");
			return (left);
		}
		left = new_op_node(NODE_PIPE, left, right, data);//post_order
	}
	return (left);
}

t_ast	*parse_command(t_data *data)
{
	if (!data->token)
		return (NULL);

	// group with parentheses
    if (!ft_strncmp((data->token)->name, "(", 2))
		return (group(data));

	// simple command
	return (cmd_node_ast(data));
}


