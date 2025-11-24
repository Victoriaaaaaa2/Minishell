/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_lst_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 20:26:47 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/21 14:21:00 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_ast	*ft_init_cmd_node(t_data *data)
{
	t_ast	*node;

	node = malloc(sizeof(t_ast));
	if (!node)
		ft_exit_msh(EXIT_FAILURE, "cmd node creation failed", data);
	node->type = NODE_COMMAND;
	node->u_ast.cmd.argv = NULL;
	node->u_ast.cmd.argv_expanded = NULL;
	node->u_ast.cmd.redirs_in = NULL;
	node->u_ast.cmd.redirs_out = NULL;
	node->u_ast.cmd.path = NULL;
	node->u_ast.cmd.pid = -1;
	node->u_ast.cmd.infile = -1;
	node->u_ast.cmd.outfile = -1;
	node->u_ast.cmd.is_builtin = 0;
	return (node);
}

// t_ast	*new_op_node(t_node_type type, t_ast *left, t_ast *right, t_data *data)
// {
// 	t_ast	*node;

// 	node = calloc(1, sizeof(t_ast));
// 	if (!node)
// 		ft_exit_msh(EXIT_FAILURE, "op node creation failed", data);
// 	node->type = type;
// 	node->u_ast.s_op.left = left;
// 	node->u_ast.s_op.right = right;
// 	return (node);
// }

void	ft_lstadd_redir(t_redir *r, t_ast *cmd, t_data *data)
{
	t_list	*redir_list;

	redir_list = ft_lstnew(r);
	if (!redir_list)
	{
		ft_free_redir(r);
		ft_exit_msh(EXIT_FAILURE, "ft_lstadd_redir: malloc failed", data);
	}
	if (r->redir_type == R_IN || r->redir_type == R_HEREDOC)
		ft_lstadd_back(&cmd->u_ast.cmd.redirs_in, redir_list);
	else
		ft_lstadd_back(&cmd->u_ast.cmd.redirs_out, redir_list);
}
