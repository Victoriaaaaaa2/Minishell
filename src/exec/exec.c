/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: Invalid date        by                   #+#    #+#             */
/*   Updated: 2025/10/22 15:52:16 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../includes/minishell.h"

static int	ft_exec_and(t_ast *ast, t_data *data, t_list *envp_list)
{
	int	left_status;

	left_status = 0;
	if (ast->type != NODE_COMMAND) //why this check ?
	{
		left_status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list, -1);
			if (left_status == 0)
				return (ft_recursive_exec(ast->u_ast.s_op.right, data, envp_list, -1));
	}
	return (left_status);
}

static int	ft_exec_or(t_ast *ast, t_data *data, t_list *envp_list)
{
	int left_status;

	left_status = 0;
	if (ast->type != NODE_COMMAND)
	{
		left_status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list, -1);
		if (left_status != 0)
			return (ft_recursive_exec(ast->u_ast.s_op.right, data, envp_list, -1));
	}
	return (left_status);
}

int	ft_recursive_exec(t_ast *ast, t_data *data, t_list *envp_list, int previous_pfd_write)
{
	if (!data->ast)
		return (0);
	if (ast->type == NODE_AND)
		return (ft_exec_and(ast, data, envp_list));
	if (ast->type == NODE_OR)
		return (ft_exec_or(ast, data, envp_list));
	if (ast->type == NODE_PIPE)
		return (ft_exec_pipe(ast, data, envp_list, previous_pfd_write));
	if (ast->type == NODE_COMMAND)
		return (ft_exec_cmd(ast, data, envp_list));
	return (0);
}
