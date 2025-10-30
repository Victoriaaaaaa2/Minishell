/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 19:37:30 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/30 17:48:54 by michel_32        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// static int	ft_save_hdoc(t_data *d, t_redir *r)
// {
// 	r->redir_type = R_HEREDOC;
// 	r->hdoc_fd = ft_write_hdoc(((t_token *)(d->token->next->cont))->name,
// 			d);
// 	if (r->hdoc_fd == -1)
// 		return (-1);
// }

t_redir	*ft_save_redir(t_data *d)
{
	t_redir	*r;

	r = malloc(sizeof(t_redir));
	if (!r)
		error_exit(EXIT_FAILURE, "ft_new_redirection: malloc error", d);
	r->hdoc_fd = -1;
	if (((t_token *)(d->token->cont))->type == REDIR_IN)
		r->redir_type = R_IN;
	if (((t_token *)(d->token->cont))->type == REDIR_OUT)
		r->redir_type = R_OUT;
	if (((t_token *)(d->token->cont))->type == REDIR_APPEND)
		r->redir_type = R_APPEND;
	if (((t_token *)(d->token->cont))->type == HEREDOC)
	{
		r->redir_type = R_HEREDOC;
		r->hdoc_fd = ft_write_hdoc(((t_token *)(d->token->next->cont))->name,
				d);
		if (r->hdoc_fd == -1)
			return (free(r), NULL);
	}
	d->token = d->token->next;
	r->target = ft_strdup(((t_token *)(d->token->cont))->name);
	if (!r->target)
		error_exit(EXIT_FAILURE, "ft_new_redirection: malloc error", d);
	return (r);
}

static int	ft_get_cmd_data(t_ast *cmd, t_data *data)
{
	t_redir	*r;
	int		i;

	i = 0;
	ft_bzero(cmd->u_ast.cmd.argv, sizeof(char *) * cmd->u_ast.cmd.argc + 1);
	while (data->token && !ft_is_token_control_operator(data->token))
	{
		if (ft_is_a_redir(data->token))
		{
			r = ft_save_redir(data);
			if (r == NULL)
				return (0);
			ft_lstadd_redir(r, cmd, data);
			data->token = (data->token)->next;
			continue ;
		}
		cmd->u_ast.cmd.argv[i++] = ft_strdup(((t_token *)(data->token->cont))->name);
		if (!cmd->u_ast.cmd.argv[i - 1])
			error_exit(EXIT_FAILURE, "ft_get_cmd_data: malloc error", data);
		data->token = (data->token)->next;
	}
	return (1);
}

/*
 * Creates a new ast cmd node. If (ft_get_cmd_data(cmd, data) == 0) a SIGINT
 * has been catched during a heredoc (see ft_write_hdoc())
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
