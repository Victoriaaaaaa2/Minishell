/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_lst_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 20:26:47 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/07 18:08:04 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// t_ast *new_cmd_node(char **argv, t_redir *redirs, t_data *data)
// {
//     t_ast	*node;

// 	node = malloc(sizeof(t_ast));
//     if (!node)
// 		error_exit("cmd node creation failed\n", data);
//     node->type = NODE_COMMAND;
//     node->u_ast.cmd.argv = argv;
//     node->u_ast.cmd.redirs = redirs;
//     node->u_ast.cmd.path = NULL;
//     node->u_ast.cmd.pid = -1;
//     node->u_ast.cmd.infile = STDIN_FILENO;
//     node->u_ast.cmd.outfile = STDOUT_FILENO;
//     node->u_ast.cmd.to_expand = 1;
//     node->u_ast.cmd.is_builtin = 0;
//     return node;
// }

t_ast *ft_init_cmd_node(t_data *data)
{
    t_ast	*node;

	  node = malloc(sizeof(t_ast));
    if (!node)
		error_exit("cmd node creation failed\n", data);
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
		error_exit("op node creation failed\n", data);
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
// 		error_exit("redir node creation failed\n", data);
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
