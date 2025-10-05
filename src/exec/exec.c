/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 18:37:31 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/05 20:00:13 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	exec_and(t_ast *ast, t_data *data)
{
	int	left_status;

	left_status = exec(ast->u_ast.s_op.left, data);
	if (left_status == 0)
		return (exec(ast->u_ast.s_op.right, data));
	return (left_status);
}

void	exec_or(t_ast *ast, t_data *data)
{
	int left_status;
	
	left_status = exec(ast->u_ast.s_op.left, data);
	if (left_status != 0)
		return (exec(ast->u_ast.s_op.right, data));
	return (left_status);
}

int	exec(t_ast *ast, t_data *data)
{
	if (!data->ast)
		return ;
	if (data->ast->type == NODE_AND)
		exec_and(ast, data);
	if (data->ast->type == NODE_OR)
		exec_or(ast, data);
	if (data->ast->type == NODE_PIPE)
	{
		open_infile(ast, data);
		open_outfile(ast, data);	
		exec_pipe(data->ast);
	}
	if (data->ast->type == NODE_COMMAND)
		exec_cmd(data->ast);
}
