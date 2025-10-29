/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 19:37:30 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/29 15:18:20 by michel_32        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_redir	*ft_save_redir(t_data *data)
{
	t_redir	*r;

	// t_list	*redir_list;
	r = malloc(sizeof(t_redir));
	if (!r)
		error_exit(EXIT_FAILURE, "ft_new_redirection: redir malloc failed",
			data);
	r->heredoc_fd = -1;
	if (((t_token *)(data->token->content))->type == REDIR_IN)
		r->redir_type = R_IN;
	if (((t_token *)(data->token->content))->type == REDIR_OUT)
		r->redir_type = R_OUT;
	if (((t_token *)(data->token->content))->type == REDIR_APPEND)
		r->redir_type = R_APPEND;
	if (((t_token *)(data->token->content))->type == HEREDOC)
	{
		r->redir_type = R_HEREDOC;
		r->heredoc_fd = ft_write_tmp_hdoc(((t_token *)(data->token->next->content))->name,
				data);
		if (r->heredoc_fd == -1) // need to do it even if syntax errors after
			return (free(r), NULL);
	}
	data->token = data->token->next;
	r->target = ft_strdup(((t_token *)(data->token->content))->name);
	if (!r->target)
		error_exit(EXIT_FAILURE,
			"ft_new_redirection: redir->target malloc failed", data);
	return (r);
}

static int	ft_get_cmd_data(t_ast *cmd, t_data *data)
{
	t_list	*redir_list;
	t_redir	*r;
	int		i;

	t_list *redir; // change this c'est moche
	i = 0;
	ft_bzero(cmd->u_ast.cmd.argv, sizeof(char *) * cmd->u_ast.cmd.argc + 1);
	while (data->token && !ft_is_token_control_operator(data->token))
	{
		if (ft_is_a_redir(data->token))
		{
			redir = data->token;
			r = ft_save_redir(data);
			if (r == NULL)
				return (0);
			redir_list = ft_lstnew(r);
			if (ft_is_a_redir_in(redir))
				ft_lstadd_back(&cmd->u_ast.cmd.redirs_in, redir_list);
			else
				ft_lstadd_back(&cmd->u_ast.cmd.redirs_out, redir_list);
			data->token = (data->token)->next;
			continue ;
		}
		cmd->u_ast.cmd.argv[i++] = ft_strdup(((t_token *)(data->token->content))->name);
		if (!cmd->u_ast.cmd.argv[i - 1])
			error_exit(EXIT_FAILURE, "ft_get_cmd_data: malloc error", data);
		data->token = (data->token)->next;
	}
	return (1);
}
/*
* Creates a new ast cmd node. If (ft_get_cmd_data(cmd, data) == 0) a SIGINT 
* has been catched during a heredoc (see ft_write_tmp_hdoc())
*/
t_ast	*ft_create_cmd_node_ast(t_data *data)
{
	t_ast	*cmd;

	cmd = ft_init_cmd_node(data);
	cmd->u_ast.cmd.argc = count_argc(data);
	cmd->u_ast.cmd.argv = malloc(sizeof(char *) * (cmd->u_ast.cmd.argc + 1));
	if (!cmd->u_ast.cmd.argv)
		error_exit(EXIT_FAILURE, "ft_create_cmd_node_ast: malloc error", data);
	cmd->u_ast.cmd.argv[cmd->u_ast.cmd.argc] = NULL;
	if (ft_get_cmd_data(cmd, data) == 0)
		return (ft_free_ast(&cmd), NULL);
	return (cmd);
}
