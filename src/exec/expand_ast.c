/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_ast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 19:55:19 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/21 16:10:27 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*expand_heredoc(char *to_expand, t_data *data)
{
	char	*str;
	char	*tmp;

	data->cur = 0;
	str = NULL;
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
			str = expand_quotes_heredoc(str, to_expand, data, '\'');
		else if (to_expand[data->cur] == '\"')
			str = expand_quotes_heredoc(str, to_expand, data, '\"');
		else
		{
			tmp = get_basic(to_expand, data);
			if (!tmp)
				return (tmp);
			str = ft_strjoin_expand(str, tmp, data);
		}
	}
	return (str);
}

/*
return values :
		NULL:			an allocation failed
		1:				to_expand was only containing one '$' followed by an env var to expand,
						and it was not found (e.g. `$inexistant')
		anything else:	the function successfully expanded to_expand
*/
char	*expand(char *to_expand, t_data *data)
{
	char	*str;
	char	*tmp;

	data->cur = 0;
	str = NULL;
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
			str = ft_strjoin_expand(str, get_single_quotes(to_expand, data), data);
		else if (to_expand[data->cur] == '\"')
			str = ft_strjoin_expand(str, expand_quotes(to_expand, data, '"'), data);
		else
		{
			tmp = get_basic(to_expand, data);
			if (!tmp)
				return (tmp);
			str = ft_strjoin_expand(str, tmp, data);
		}
	}
	return (str);
}

void	ft_expand_argv(t_cmd *cmd, t_data *data)
{
	char	*expanded;
	int		j;
	int		i;

	i = 0;
	j = 0;
	while (cmd->argv[i])
	{
		expanded = expand(cmd->argv[i], data);
		free(cmd->argv[i]);
		cmd->argv[i] = NULL;
		if (expanded)
			cmd->argv[j++] = expanded;
		i++;
	}
}

void	ft_argv_to_list(t_cmd *cmd, t_data *data)
{
	char	*expanded;
	t_list	*argv_expanded;
	t_list	*head;
	int		i;

	head = NULL;
	i = 0;
	while (cmd->argv[i])
	{
		expanded = expand(cmd->argv[i], data);
		if (expanded)
			argv_expanded = ft_split_expander(expanded, data);
		free(expanded);
		ft_lstadd_back(&head, argv_expanded);
		i++;
	}
	cmd->argv_expanded = head;
	// t_list	*current=head;
	// while (current)
	// {
	// 	printf("%s\n", (char *)(current->cont));
	// 	current = current->next;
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
		res[i] = ft_strdup((char *)(current->cont));
		if (!res[i])
		{
			free_split(res);
			ft_exit_msh(1, "expanded_lst_to_array: malloc failed", data);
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
				ft_expand_heredocs(ast, data);
		}
		else
		{
			expanded = expand(((t_redir *)cur->cont)->target, data);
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

	if (!ft_strcmp(ast->u_ast.cmd.argv[0], "export"))
		ft_expand_argv(&ast->u_ast.cmd, data);
	else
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
		expanded = expand(((t_redir *)cur->cont)->target, data);
		free(((t_redir *)cur->cont)->target);
		((t_redir *)cur->cont)->target = NULL;
		((t_redir *)cur->cont)->target = expanded;
		cur = cur->next;
	}
}
