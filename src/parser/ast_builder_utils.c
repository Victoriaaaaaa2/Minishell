/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_builder_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 15:46:52 by michel_32         #+#    #+#             */
/*   Updated: 2025/10/30 16:01:01 by michel_32        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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
 * Searches for the AND / OR (sub)tree root, that is the AND / OR
 * at the most far right position in the search range and
 * that is not between parenthesis.
 *
 * The search is made from t_begin with at most len tokens. The root index
 * is saved in *root_idx.
 */
t_list	*ft_search_and_or_root(t_list *t_begin, size_t len, size_t *root_idx)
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
		if (((t_token *)(cur->content))->type == PAREN_OPEN)
			cur = ft_ignore_parenthesis(cur, &idx);
		cur = cur->next;
		idx++;
		if (cur && idx < len && (((t_token *)(cur->content))->type == AND
			|| ((t_token *)(cur->content))->type == OR))
		{
			root = cur;
			*root_idx = idx++;
			cur = cur->next;
		}
	}
	if (!root)
		(*root_idx) = 0;
	return (root);
}

/*
* Same behavior as ft_search_and_or_root(). 
*/
t_list	*ft_search_pipe(t_list *t_begin, size_t len, size_t *root_idx)
{
	t_list	*cur;
	t_list	*root;
	size_t	idx;

	idx = 0;
	cur = t_begin;
	root = NULL;
	while (cur && idx < len && ((t_token *)(cur->content))->type != PIPE)
	{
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
		}
	}
	if (!root)
		(*root_idx) = 0;
	return (root);
}
