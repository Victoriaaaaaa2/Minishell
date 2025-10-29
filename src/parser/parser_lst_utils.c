/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_lst_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 20:26:47 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/15 11:51:06 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_ast *ft_init_cmd_node(t_data *data)
{
    t_ast	*node;

	  node = malloc(sizeof(t_ast));
    if (!node)
		error_exit(EXIT_FAILURE, "cmd node creation failed", data);
    node->type = NODE_COMMAND;
    node->u_ast.cmd.argv = NULL;
    node->u_ast.cmd.redirs_in = NULL;
    node->u_ast.cmd.redirs_out = NULL;
    node->u_ast.cmd.path = NULL;
    node->u_ast.cmd.pid = -1;
    node->u_ast.cmd.infile = -1;
    node->u_ast.cmd.outfile = -1;
    node->u_ast.cmd.is_builtin = 0;
    return node;
}

t_ast *new_op_node(t_node_type type, t_ast *left, t_ast *right, t_data *data)
{
    t_ast	*node;

	  node = calloc(1, sizeof(t_ast));
    if (!node)
		error_exit(EXIT_FAILURE, "op node creation failed", data);
    node->type = type;
    node->u_ast.s_op.left = left;
    node->u_ast.s_op.right = right;
    return node;
}

// t_redir *new_redir_node(const char *target, t_redir_type type, t_data *data)
// {
//     t_redir	*r;

// 	r = malloc(sizeof(t_redir));
//     if (!r)
// 		error_exit(EXIT_FAILURE, "redir node creation failed", data);
//     r->target = ft_strdup(target);
//     r->redir_type = type;
//     r->heredoc_fd = -1;
//     r->to_expand = 1;
//     return r;
// }

// void add_redir(t_redir **redir, t_redir *new)
// {
// 	t_redir	*tmp;

//     tmp = *redir;
//     if (!tmp)
//         *redir = new;
//     else
//     {
//         while (tmp->next)
//             tmp = tmp->next;
//         tmp->next = new;
//     }
// }
