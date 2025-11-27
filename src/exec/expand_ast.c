/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_ast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 19:55:19 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/27 16:04:00 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_expand_argv(t_cmd *cmd, t_data *data)
{
	char	*expanded;
	int		j;
	int		i;

	i = 0;
	j = 0;
	while (cmd->argv[i])
	{
		expanded = expand_string(cmd->argv[i], data);
		free(cmd->argv[i]);
		cmd->argv[i] = NULL;
		if (expanded)
			cmd->argv[j++] = expanded;
		i++;
	}
}

void	ft_argv_to_list(t_cmd *cmd, t_data *data)
{
	t_list	*argv_expanded;
	t_list	*head;
	int		i;

	head = NULL;
	i = 0;
	while (cmd->argv[i])
	{
		argv_expanded = expand(cmd->argv[i], data);
		if (argv_expanded && argv_expanded != (t_list *)1)
			ft_lstadd_back(&head, argv_expanded);
		i++;
	}
	cmd->argv_expanded = head;
	// t_list *cur = head;
	// while (cur)
	// {
	// 	printf("%p\n", (char *)(cur->cont));
	// 	cur = cur->next;
	// }
}

char	**expanded_lst_to_array(t_list *list, t_data *data)
{
	char	**res;
	int		i;
	int		size;
	t_list	*current;

	i = 0;
	size = ft_lstsize(list);
	current = list;
	res = (char **)malloc(sizeof(char *) * (size + 1));
	if (!res)
		ft_exit_msh(EXIT_FAILURE, "list_to_array malloc error", data);
	ft_bzero(res, (sizeof(char *) * (size + 1)));
	while (current)
	{
		if ((current->cont))
		{
			res[i] = ft_strdup((char *)(current->cont));
			if (!res[i])
			{
				free_split(res);
				ft_exit_msh(1, "expanded_lst_to_array: malloc failed", data);
			}
		}
		i++;
		current = current->next;
	}
	res[i] = NULL;
	return (res);
}

void	ft_expand_redirs_in(t_ast *ast, t_data *data)
{
	t_list	*cur;
	char	*expanded;

	cur = ast->u_ast.cmd.redirs_in;
	while (cur)
	{
		if (((t_redir *)cur->cont)->redir_type == R_HEREDOC)
		{
			if (!ft_strchr(((t_redir *)(cur->cont))->target,  '\'')
				&& !ft_strchr(((t_redir *)(cur->cont))->target,  '"'))
				ft_expand_heredocs(cur, data);
		}
		else
		{
			expanded = expand_string(((t_redir *)cur->cont)->target, data);
			free(((t_redir *)cur->cont)->target);
			((t_redir *)cur->cont)->target = NULL;
			((t_redir *)cur->cont)->target = expanded;
		}
		cur = cur->next;
	}
}

void	ft_expand_ast(t_ast *ast, t_data *data)
{
	t_list	*cur;
	char	*expanded;
	char	**array;

	if (ast->u_ast.cmd.argv[0] && !ft_strcmp(ast->u_ast.cmd.argv[0], "export"))
		ft_expand_argv(&ast->u_ast.cmd, data);
	else if (ast->u_ast.cmd.argv[0])
	{
		ft_argv_to_list(&ast->u_ast.cmd, data);
		array = expanded_lst_to_array(ast->u_ast.cmd.argv_expanded, data);
		free_split(ast->u_ast.cmd.argv);
		ast->u_ast.cmd.argv = array;
	}
	ft_expand_redirs_in(ast, data);
	cur = ast->u_ast.cmd.redirs_out;
	while (cur)
	{
		expanded = expand_string(((t_redir *)cur->cont)->target, data);
		free(((t_redir *)cur->cont)->target);
		((t_redir *)cur->cont)->target = NULL;
		((t_redir *)cur->cont)->target = expanded;
		cur = cur->next;
	}
}
