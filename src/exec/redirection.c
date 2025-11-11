 /* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:34:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/26 18:49:05 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_open_dup_infiles(t_ast *cmd, t_data *data)
{
	t_list	*cur;

	cur = cmd->u_ast.cmd.redirs_in;
	while (cur)
	{
		if (((t_redir *)(cur->cont))->redir_type != R_HEREDOC)
		{
			cmd->u_ast.cmd.infile = open(((t_redir *)(cur->cont))->target,
					O_RDONLY);
			if (cmd->u_ast.cmd.infile == -1)
			{
				ft_close_all_pipes_fds(data);
				if (errno == ENOENT || errno == EACCES)
				{
					perror(((t_redir *)(cur->cont))->target);
					ft_exit_msh(EXIT_FAILURE, NULL, data);
				}
				else
					ft_exit_msh(EXIT_FAILURE, "infile open() error", data);
			}
		}
		else
			cmd->u_ast.cmd.infile = ((t_redir *)(cur->cont))->hdoc_fd;
		if (dup2(cmd->u_ast.cmd.infile, STDIN_FILENO) == -1)
		{
			ft_close_all_pipes_fds(data);
			ft_exit_msh(EXIT_FAILURE, "infile dup2() error", data);
		}
		close(cmd->u_ast.cmd.infile);
		cur = cur->next;
	}
}

void	ft_open_dup_outfiles(t_ast *cmd, t_data *data)
{
	t_list	*cur;

	cur = cmd->u_ast.cmd.redirs_out;
	while (cur)
	{
		if (((t_redir *)(cur->cont))->redir_type == R_APPEND)
			cmd->u_ast.cmd.outfile = open(((t_redir *)(cur->cont))->target,
					O_CREAT | O_WRONLY | O_APPEND, 0644);
		else
			cmd->u_ast.cmd.outfile = open(((t_redir *)(cur->cont))->target,
					O_CREAT | O_WRONLY | O_TRUNC, 0644);
		// write(1, &"c", 1);
		// printf("outfile:%s", ((t_redir *)(cur->cont))->target);
		if (cmd->u_ast.cmd.outfile == -1)
		{
			ft_close_all_pipes_fds(data);
			if (errno == EACCES)
			{
				perror(((t_redir *)(cur->cont))->target);
				ft_exit_msh(EXIT_FAILURE, NULL, data);
			}
			else
				ft_exit_msh(EXIT_FAILURE, "outfile open() error", data);
		}
		if (dup2(cmd->u_ast.cmd.outfile, STDOUT_FILENO) == -1)
		{
			ft_close_all_pipes_fds(data);
			ft_exit_msh(EXIT_FAILURE, "dup2 outfile error", data);
		}
		close(cmd->u_ast.cmd.outfile);
		cur = cur->next;
	}
}
