/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:17:25 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/28 15:27:59 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	free_cmd(t_cmd *cmd)
{
	t_list	*next;

	if (!cmd)
		return ;
	if (cmd->argv)
		free_split(cmd->argv);
	// if (cmd->argv_expanded)
	// 	ft_lstclear(&cmd->argv_expanded, free);
	while (cmd->redirs_in)
	{
		next = ((cmd->redirs_in))->next;
		ft_free_redir((t_redir *)(cmd->redirs_in->cont));
		free(cmd->redirs_in);
		cmd->redirs_in = next;
	}
	while (cmd->redirs_out)
	{
		next = cmd->redirs_out->next;
		ft_free_redir((t_redir *)(cmd->redirs_out->cont));
		free(cmd->redirs_out);
		cmd->redirs_out = next;
	}
	if (cmd->path)
		free(cmd->path);
}

void	ft_free_ast(t_ast **node)
{
	t_ast	*n;

	if (!node || !*node)
		return ;
	n = *node;
	if (n->type == NODE_COMMAND)
		free_cmd(&n->u_ast.cmd);
	else
	{
		ft_free_ast(&n->u_ast.s_op.left);
		ft_free_ast(&n->u_ast.s_op.right);
	}
	free(n);
	*node = NULL;
}

void	ft_exit_msh(int exit_code, char *msg, t_data *data)
{
	ft_clean_up(data);
	if (msg && msg[0])
	{
		write(2, msg, ft_strlen(msg));
		write(2, "\n", 1);
	}
	rl_clear_history();
	exit(exit_code);
}

void	ft_light_clean_up(t_data *data)
{
	if (data->token_begin)
		ft_lstclear(&data->token_begin, ft_free_token);
	if (data->ast)
		ft_free_ast(&data->ast);
	if (data->pfd_list)
		ft_lstclear(&data->pfd_list, free);
	if (data->line)
	{
		free(data->line);
		data->line = NULL;
	}
}

void	ft_clean_up(t_data *data)
{
	ft_light_clean_up(data);
	if (data->envp_list)
		ft_lstclear(&data->envp_list, ft_free_env);
	free(data->pwd);
	free(data->oldpwd);
}
