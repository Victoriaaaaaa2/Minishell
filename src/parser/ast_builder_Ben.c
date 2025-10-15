/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_builder_Ben.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 11:01:18 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/15 19:18:07 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
/*
*len indicates the length of the token list to analyze
*/
// t_ast *ft_parse_and_or(t_data *data, t_list *t_begin, size_t len)
// {
// 	size_t	root_idx;
// 	t_list	*root_token;
// 	t_ast	*root_ast;

// 	root_idx = 0;
// 	root_ast = malloc(sizeof(t_ast)); //init function to free if not NULL ?
// 	if (!root_ast)
// 		error_exit("ft_parse_and_or: root_ast malloc fail", data);
// 	root_token = ft_search_and_or_root(t_begin, len, &root_idx);
// 	if (!root_token) //if no AND OR root
// 	{
// 		root_token = ft_search_pipe(t_begin, len, &root_idx);
// 		if (root_token) //if pipe found
// 			root_ast = ft_parse_pipe(data, t_begin, len); //parse_and_or inside parse_pipe
// 		else
// 			root_ast = ft_parse_cmd(data, t_begin, len); //parse_and_or inside parse_cmd
// 		return (root_ast);
// 	}
// 	if (((t_token *)(root_token->content))->type == AND)
// 		root_ast->type = NODE_AND;
// 	else
// 		root_ast->type = NODE_OR;
// 	root_ast->u_ast.s_op.left = ft_parse_and_or(data, t_begin, root_idx);
// 	root_ast->u_ast.s_op.right = ft_parse_and_or(data, root_token->next, len - root_idx - 1);
// 	return (root_ast);
// }

t_ast *ft_parse_and_or(t_data *data, t_list *t_begin, size_t len)
{
	size_t	root_idx;
	t_list	*root_token;
	t_ast	*root_ast;

	root_idx = 0;
	root_token = ft_search_and_or_root(t_begin, len, &root_idx);
	if (!root_token) //if no AND OR root
	{
		root_token = ft_search_pipe(t_begin, len, &root_idx);
		if (root_token) //if pipe found
		root_ast = ft_parse_pipe(data, t_begin, len); //parse_and_or inside parse_pipe
		else
		root_ast = ft_parse_cmd(data, t_begin, len); //parse_and_or inside parse_cmd
		return (root_ast);
	}
	else
	{
		root_ast = malloc(sizeof(t_ast)); //init function to free if not NULL ?
		if (!root_ast)
			error_exit("ft_parse_and_or: root_ast malloc fail", data);
		if (((t_token *)(root_token->content))->type == AND)
			root_ast->type = NODE_AND;
		else
			root_ast->type = NODE_OR;
		root_ast->u_ast.s_op.left = ft_parse_and_or(data, t_begin, root_idx);
		root_ast->u_ast.s_op.right = ft_parse_and_or(data, root_token->next, len - root_idx - 1);
		return (root_ast);
	}

}

// t_ast	*ft_parse_pipe(t_data *data, t_list *t_begin, size_t len)
// {
// 	size_t	root_idx;
// 	t_ast	*root_ast;
// 	t_list	*root_token;

// 	root_idx = 0;
// 	root_ast = malloc(sizeof(t_ast)); //init function to free if not NULL ?
// 	if (!root_ast)
// 		error_exit("ft_parse_pipe: root_ast malloc fail", data);
// 	root_token = ft_search_pipe(t_begin, len, &root_idx);
// 	if (!root_token) //pipe not found
// 	{
// 		root_ast = ft_parse_cmd(data, t_begin, len);
// 		return (root_ast);
// 	}
// 	root_ast->type = NODE_PIPE;
// 	root_ast->u_ast.s_op.left = ft_parse_pipe(data, t_begin, root_idx);
// 	root_ast->u_ast.s_op.right = ft_parse_cmd(data, root_token->next, len - root_idx - 1);
// 	return (root_ast);
// }

t_ast	*ft_parse_pipe(t_data *data, t_list *t_begin, size_t len)
{
	size_t	root_idx;
	t_ast	*root_ast;
	t_list	*root_token;

	root_idx = 0;
	root_token = ft_search_pipe(t_begin, len, &root_idx);
	if (!root_token) //pipe not found
	{
		root_ast = ft_parse_cmd(data, t_begin, len);
		return (root_ast);
	}
	else
	{
		root_ast = malloc(sizeof(t_ast)); //init function to free if not NULL ?
		if (!root_ast)
			error_exit("ft_parse_pipe: root_ast malloc fail", data);
		root_ast->type = NODE_PIPE;
		root_ast->u_ast.s_op.left = ft_parse_pipe(data, t_begin, root_idx);
		root_ast->u_ast.s_op.right = ft_parse_cmd(data, root_token->next, len - root_idx - 1);
		return (root_ast);
	}
}

/*
* creating a cmd node. When this function is called we expect that the only parenthesis
* left are between a cmd, since other parenthesis have been treated in parse_pipe
*/
t_ast	*ft_parse_cmd(t_data *data, t_list *t_begin, size_t len)
{
	t_ast	*cmd;

	if (((t_token *)(t_begin->content))->type == PAREN_OPEN)
	{
		cmd = ft_parse_and_or(data, t_begin->next, len - 2);
		return (cmd);
	}
	data->token = t_begin;
	cmd = cmd_node_ast(data);
	data->token = data->token_begin; //reset data->token
	return (cmd);
}

t_list	*ft_ignore_parenthesis(t_list *cur, size_t *idx)
{
	size_t	paren_open;

	paren_open = 1;
	while (paren_open)
	{
		cur = cur->next;
		(*idx)++;
		if (((t_token *)(cur->content))->type == PAREN_OPEN)
			paren_open++;
		if (((t_token *)(cur->content))->type == PAREN_CLOSE)
			paren_open--;
	}
	return (cur);
}

/*
* searching for the AND / OR root if applicable, that is the AND / OR
* at the most far right position that is not between parenthesis
* The search is made from t_begin with at most len tokens. The root index
* is saved in *root_idx.
*/
t_list  *ft_search_and_or_root(t_list* t_begin, size_t len, size_t *root_idx)
{
	t_list	*cur;
	t_list	*root;
	size_t	idx;

	idx = 0;
	cur = t_begin;
	root = NULL;
		while (cur && idx < len && ((t_token *)(cur->content))->type != AND
			&& ((t_token *)(cur->content))->type != OR)
		{
			// printf("current token: %s\n", cur->name);
			if (((t_token *)(cur->content))->type == PAREN_OPEN)
				cur = ft_ignore_parenthesis(cur, &idx);
			cur = cur->next;
			idx++;
			if (cur && idx < len && (((t_token *)(cur->content))->type == AND
				|| ((t_token *)(cur->content))->type == OR))
			{
				root = cur;
				*root_idx = idx;
				cur = cur->next;
				idx++;
				// printf("root token is: %s\n", root->name);
			}
		}
	if (!root)
		(*root_idx) = 0;
	return (root);
}

/*
* reinitialize root_idx to 0 if no pipe root token is found
*/
t_list	*ft_search_pipe(t_list *t_begin, size_t len,size_t *root_idx)
{
	t_list	*cur;
	t_list	*root;
	size_t	idx;

	idx = 0;
	cur = t_begin;
	root = NULL;
		while (cur && idx < len && ((t_token *)(cur->content))->type != PIPE)
		{
			// printf("current token: %s\n", cur->name);
			if (((t_token *)(cur->content))->type == PAREN_OPEN)
				cur = ft_ignore_parenthesis(cur, &idx);
			cur = cur->next;
			idx++;
			if (cur && idx < len && ((t_token *)(cur->content))->type == PIPE)
			{
				root = cur;
				*root_idx = idx;
				cur = cur->next;
				idx++;
				// printf("root token is: %s\n", root->name);
			}
		}
	if (!root)
		(*root_idx) = 0;
	return (root);
}

