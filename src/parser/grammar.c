/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 19:37:30 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/24 18:01:35 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	ft_save_target(t_redir *r, t_data *d)
{
	r->target = ft_strdup(((t_tkn *)(d->token->cont))->name);
	if (!r->target)
	{
		free(r);
		ft_exit_msh(EXIT_FAILURE, "ft_save_redir: malloc error", d);
	}
}

t_redir	*ft_save_redir(t_data *d)
{
	t_redir	*r;

	r = malloc(sizeof(t_redir));
	if (!r)
		ft_exit_msh(EXIT_FAILURE, "ft_save_redir: malloc error", d);
	r->hdoc_fd = -1;
	if (((t_tkn *)(d->token->cont))->type == REDIR_IN)
		r->redir_type = R_IN;
	if (((t_tkn *)(d->token->cont))->type == REDIR_OUT)
		r->redir_type = R_OUT;
	if (((t_tkn *)(d->token->cont))->type == REDIR_APPEND)
		r->redir_type = R_APPEND;
	if (((t_tkn *)(d->token->cont))->type == HEREDOC)
	{
		r->redir_type = R_HEREDOC;
		r->hdoc_fd = ft_write_hdoc(((t_tkn *)(d->token->next->cont))->name,
				d);
		if (r->hdoc_fd == -1)
			return (free(r), NULL);
	}
	d->token = d->token->next;
	ft_save_target(r, d);
	return (r);
}

static int	ft_get_cmd_data(t_ast *cmd, t_data *d)
{
	t_redir	*r;
	int		i;

	i = 0;
	ft_bzero(cmd->u_ast.cmd.argv, sizeof(char *) * (cmd->u_ast.cmd.argc + 1));
	while (d->token && !ft_is_token_control_operator(d->token))
	{
		if (ft_is_a_redir(d->token))
		{
			r = ft_save_redir(d);
			if (r == NULL)
				return (0);
			ft_lstadd_redir(r, cmd, d);
			d->token = (d->token)->next;
			continue ;
		}
		cmd->u_ast.cmd.argv[i++] = ft_strdup(((t_tkn *)(d->token->cont))->name);
		if (!cmd->u_ast.cmd.argv[i - 1])
			ft_exit_msh(EXIT_FAILURE, "ft_get_cmd_data: malloc error", d);
		d->token = (d->token)->next;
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
		ft_exit_msh(EXIT_FAILURE, "ft_create_cmd_node_ast: malloc error", data);
	cmd->u_ast.cmd.argv[cmd->u_ast.cmd.argc] = NULL;
	if (ft_get_cmd_data(cmd, data) == 0)
		return (ft_free_ast(&cmd), NULL);
	return (cmd);
}
