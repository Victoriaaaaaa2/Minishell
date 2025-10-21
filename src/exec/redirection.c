/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:34:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/21 13:16:52 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_open_dup_infiles(t_ast *cmd, t_data *data)
{
	while (cmd->u_ast.cmd.redirs_in)
	{
		if (((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->redir_type == HEREDOC)
			cmd->u_ast.cmd.infile = open(".heredoc.temp", O_RDONLY);
		else
		{
			cmd->u_ast.cmd.infile = open(((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target,
					O_RDONLY);
			if (cmd->u_ast.cmd.infile == -1)
			{
				perror(((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target);
				ft_close_all_fds(data, cmd);
				ft_clean_up(data);
				exit(EXIT_FAILURE);
			}
		}
		if (dup2(cmd->u_ast.cmd.infile, STDIN_FILENO) == -1)
		{
			ft_close_fds(cmd->u_ast.cmd.infile, cmd->u_ast.cmd.outfile);
			error_exit("dup2 infile error", data);
		}
		if (cmd->u_ast.cmd.redirs_in->next)
			close(cmd->u_ast.cmd.infile);
		cmd->u_ast.cmd.redirs_in = cmd->u_ast.cmd.redirs_in->next;
	}
}

void	ft_open_dup_outfiles(t_ast *cmd, t_data *data)
{
	while (cmd->u_ast.cmd.redirs_out)
	{
		if (((t_redir *)(cmd->u_ast.cmd.redirs_out->content))->redir_type == REDIR_APPEND)
			cmd->u_ast.cmd.outfile = open(((t_redir *)(cmd->u_ast.cmd.redirs_out->content))->target,
					O_CREAT | O_WRONLY | O_APPEND, 0644);
		else
			cmd->u_ast.cmd.outfile = open(((t_redir *)(cmd->u_ast.cmd.redirs_out->content))->target,
					O_CREAT | O_WRONLY | O_TRUNC, 0644);
		// write(1, &"c", 1);
		// printf("outfile:%s", ((t_redir *)(cmd->u_ast.cmd.redirs_out->content))->target);
		if (cmd->u_ast.cmd.outfile == -1)
		{
			perror(((t_redir *)(cmd->u_ast.cmd.redirs_out->content))->target);
			ft_clean_up(data);
			exit(EXIT_FAILURE);
		}
		if (dup2(cmd->u_ast.cmd.outfile, STDOUT_FILENO) == -1)
		{
			ft_close_fds(cmd->u_ast.cmd.infile, cmd->u_ast.cmd.outfile);
			error_exit("dup2 outfile error", data);
		}
		if (cmd->u_ast.cmd.redirs_out->next)
			close(cmd->u_ast.cmd.outfile);
		cmd->u_ast.cmd.redirs_out = cmd->u_ast.cmd.redirs_out->next;
	}
}
