/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_ast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 19:55:19 by zhwu              #+#    #+#             */
/*   Updated: 2025/12/01 14:19:15 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_list	*ft_argv_to_list(t_cmd *cmd, t_data *data)
{
	t_list	*argv_expanded;
	t_list	*head;
	int		i;

	head = NULL;
	i = 0;
	while (cmd->argv[i])
	{
		argv_expanded = expand(cmd->argv[i], data);
		if (data->malloc_failed)
		{
			ft_lstclear(&head, free);
			return (NULL);
		}
		if (argv_expanded && argv_expanded != (t_list *)1)
			ft_lstadd_back(&head, argv_expanded);
		i++;
	}
	return (head);
}

void	convert(char **res, t_list **list, t_data *data)
{
	int		i;
	t_list	*current;

	i = 0;
	current = *list;
	while (current)
	{
		if ((current->cont))
		{
			res[i] = ft_strdup((char *)(current->cont));
			if (!res[i])
			{
				ft_lstclear(list, free);
				free_split(res);
				data->malloc_failed = 1;
				return ;
			}
		}
		i++;
		current = current->next;
	}
	res[i] = NULL;
}

char	**expanded_lst_to_array(t_list **list, t_data *data)
{
	char	**res;
	int		size;

	size = ft_lstsize(*list);
	res = (char **)malloc(sizeof(char *) * (size + 1));
	if (!res)
	{
		ft_lstclear(list, free);
		data->malloc_failed = 1;
		return (NULL);
	}
	ft_bzero(res, (sizeof(char *) * (size + 1)));
	convert(res, list, data);
	return (res);
}

void	ft_expand_ast(t_ast *ast, t_data *data)
{
	char	**array;
	t_list	*head;

	if (ast->u_ast.cmd.argv[0])
	{
		head = ft_argv_to_list(&ast->u_ast.cmd, data);
		array = expanded_lst_to_array(&head, data);
		ft_lstclear(&head, free);
		free_split(ast->u_ast.cmd.argv);
		ast->u_ast.cmd.argv = array;
	}
	ft_expand_redirs_in(ast, data);
	ft_expand_redirs_out(ast, data);
}
