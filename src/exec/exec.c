/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 18:37:31 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/10 16:25:37 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	exec_and(t_ast *ast, t_data *data, t_list *envp_list)
{
	int	left_status;

	left_status = 0;
	if (ast->type != NODE_COMMAND)
	{
		left_status = exec(ast->u_ast.s_op.left, data, envp_list);
			if (left_status == 0)
				return (exec(ast->u_ast.s_op.right, data, envp_list));
	}
	return (left_status);
}

int	exec_or(t_ast *ast, t_data *data, t_list *envp_list)
{
	int left_status;

	left_status = 0;
	if (ast->type != NODE_COMMAND)
	{
		left_status = exec(ast->u_ast.s_op.left, data, envp_list);
		if (left_status != 0)
			return (exec(ast->u_ast.s_op.right, data, envp_list));
	}
	return (left_status);
}

int	exec(t_ast *ast, t_data *data, t_list *envp_list)
{
	if (!data->ast)
		return (0);
	if (ast->type == NODE_AND)
		return (exec_and(ast, data, envp_list));
	if (ast->type == NODE_OR)
		return (exec_or(ast, data, envp_list));
	if (ast->type == NODE_PIPE)
		return (exec_pipe(ast, data, envp_list));
	if (ast->type == NODE_COMMAND)
		return (exec_cmd(ast, data, envp_list));
	return (0);
}
