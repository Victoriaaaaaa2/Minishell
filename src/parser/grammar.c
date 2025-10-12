/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 19:37:30 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/12 21:13:04 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_ast	*group(t_data *data)
{
	t_ast	*inside;

	data->token = (data->token)->next;//jump '('
	inside = parse_and_or(data);
	if (!inside)
	{
		printf("syntax error : empty ()\n");
		return (NULL);
	}
	if (!data->token || ft_strncmp((data->token)->name, ")", 2))
	{
		fprintf(stderr, "syntax error: expected ')'\n");
		return (inside);
	}
	data->token = (data->token)->next;//jump ')'
	return (inside);
}

void	ft_init_redir(t_redir *r)
{
	r->near_newline = 0;
	r->redir_type = R_NONE;
	r->target = NULL;
	r->to_expand = 0;
}


t_redir	*ft_save_redir(t_data *data)
{
	t_redir	*r;

	r = malloc(sizeof(t_redir));
	if (!r)
		error_exit("ft_new_redirection: redir malloc failed", data);
	ft_init_redir(r);
	if (data->token->type == REDIR_IN)
		r->redir_type = R_IN;
	if (data->token->type == REDIR_OUT)
		r->redir_type = R_OUT;
	if (data->token->type == REDIR_APPEND)
		r->redir_type = R_APPEND;
	if (data->token->type == HEREDOC)
		r->redir_type = R_HEREDOC;
	data->token = data->token->next;
	if (!data->token)
		r->near_newline = 1;
	if (data->token && data->token->type == WORD)
	{
		r->target = ft_strdup(data->token->name);
		if (!r->target)
			error_exit("ft_new_redirection: redir->target malloc failed", data);
	}
	return (r);
}

// void	ft_handle_syntax_error(t_data *data)
// {
// 	printf("syntax error near unexpected token '%s'", data->token->name);
// 	if (data->token->type == HEREDOC)
// 	{
// 		write_temp(data->token->next->name, data);
// 		unlink(".heredoc.temp");
// 	}
// 	error_exit("", data); //qd heredoc : le error msg avant demande entree
// }

static void	ft_get_cmd_data(t_ast *cmd, t_data *data)
{
	t_list	*redir_node;
	t_redir	*r;
	t_token	*redir; //change this c'est moche
	int		i;

	i = 0;
	while (data->token && !ft_is_token_control_operator(data->token))
	{
		if (ft_is_a_redir(data->token))
		{
			redir = data->token;
			r = ft_save_redir(data);
			redir_node = ft_lstnew(r);
			if (ft_is_a_redir_in(redir))
				ft_lstadd_back(&cmd->u_ast.cmd.redirs_in, redir_node);
			else
				ft_lstadd_back(&cmd->u_ast.cmd.redirs_out, redir_node);
			data->token = (data->token)->next;
			continue ;
		}
		cmd->u_ast.cmd.argv[i++] = data->token->name;
		data->token = (data->token)->next;
	}
	heredoc_after_syntax_error(cmd); //redir_in redir_out in the same linked list ?
}

t_ast	*cmd_node_ast(t_data *data)
{
	t_ast	*cmd;

	cmd = ft_init_cmd_node(data);
	cmd->u_ast.cmd.argc = count_argc(data);
	cmd->u_ast.cmd.argv = (char **)malloc(sizeof(char *) * (cmd->u_ast.cmd.argc
				+ 1));
	if (!cmd->u_ast.cmd.argv)
		return (NULL);
	cmd->u_ast.cmd.argv[cmd->u_ast.cmd.argc] = NULL; // NULL terminating argv
	ft_get_cmd_data(cmd, data);
	return (cmd);
}
