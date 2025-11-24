/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_builder.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 11:01:18 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/22 15:14:26 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * ft_parse_and_or - Parse a sequence of pipelines joined by AND/OR operators
 * into an AST
 *
 * Parses tokens in the sublist of length 'len' starting at 't_begin' and
 * constructs an abstract syntax tree representing a left-associative chain
 * of commands combined with the shell boolean operators '&&' and '||'.
 *
 * Parameters:
 *  - data: parser/context object containing parser state, error reporting
 * and allocation utilities.
 *  - t_begin: pointer to the first t_list t_tkn node to parse.
 *  - len: number of tokens to consider from t_begin.
 *
 * Behavior:
 *  - Builds a binary AST where each root node represents an AND/OR operator and
 *    each leaf node represents a pipeline or a command.
 *  - Preserves operator semantics and left-to-right associativity
 *    so that evaluation order matches typical shell semantics.
 *  - Parenthesis are supported only for priorities and are not building a
 *    subshell in this version.
 *
 * Return:
 *  - Pointer to the root t_ast node on success (heap-allocated).
 *  - NULL when catching a SIGINT in a heredoc inside a pipeline.
 *  - no return on malloc error. In this case, ft_exit_msh()
 * 	is called to cleanup and exit().
 *
 */
t_ast	*ft_parse_and_or(t_data *data, t_list *t_begin, size_t len)
{
	size_t	root_idx;
	t_list	*root_token;
	t_ast	*root_ast;

	root_idx = 0;
	root_token = ft_search_and_or_root(t_begin, len, &root_idx);
	if (!root_token)
		return (ft_parse_pipe(data, t_begin, len));
	else
	{
		root_ast = malloc(sizeof(t_ast));
		if (!root_ast)
			ft_exit_msh(EXIT_FAILURE, "ft_parse_and_or: root_ast malloc fail",
				data);
		if (((t_tkn *)(root_token->cont))->type == AND)
			root_ast->type = NODE_AND;
		else
			root_ast->type = NODE_OR;
		root_ast->u_ast.s_op.left = ft_parse_and_or(data, t_begin, root_idx);
		root_ast->u_ast.s_op.right = ft_parse_and_or(data, root_token->next, len
				- root_idx - 1);
		if (!root_ast->u_ast.s_op.left || !root_ast->u_ast.s_op.right)
			return (NULL);
		return (root_ast);
	}
}

t_ast	*ft_parse_pipe(t_data *data, t_list *t_begin, size_t len)
{
	size_t	root_idx;
	t_ast	*root_ast;
	t_list	*root_token;

	root_idx = 0;
	root_token = ft_search_pipe(t_begin, len, &root_idx);
	if (!root_token)
		return (ft_parse_cmd(data, t_begin, len));
	else
	{
		root_ast = ft_calloc(1, sizeof(t_ast));
		if (!root_ast)
			ft_exit_msh(EXIT_FAILURE, "ft_parse_pipe: malloc fail", data);
		root_ast->type = NODE_PIPE;
		root_ast->u_ast.s_op.left = ft_parse_pipe(data, t_begin, root_idx);
		if (!root_ast->u_ast.s_op.left)
			return (free(root_ast), NULL);
		root_ast->u_ast.s_op.right = ft_parse_cmd(data, root_token->next, len
				- root_idx - 1);
		if (!root_ast->u_ast.s_op.right)
			return (ft_free_ast(&root_ast), NULL);
		return (root_ast);
	}
}

/*
* Creates a cmd node. If an opening parenthesis is found,
* ft_parse_and_or is called again to parse the content between
* the parenthesis.
*/
t_ast	*ft_parse_cmd(t_data *data, t_list *t_begin, size_t len)
{
	t_ast	*cmd;

	if (((t_tkn *)(t_begin->cont))->type == PAREN_OPEN)
	{
		cmd = ft_parse_and_or(data, t_begin->next, len - 2);
		return (cmd);
	}
	data->token = t_begin;
	cmd = ft_create_cmd_node_ast(data);
	data->token = data->token_begin;
	return (cmd);
}
