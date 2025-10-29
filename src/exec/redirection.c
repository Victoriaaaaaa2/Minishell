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
		if (((t_redir *)(cur->content))->redir_type == R_HEREDOC)
			cmd->u_ast.cmd.infile = ((t_redir *)(cur->content))->heredoc_fd;
		else
		{
			cmd->u_ast.cmd.infile = open(((t_redir *)(cur->content))->target,
					O_RDONLY);
			if (cmd->u_ast.cmd.infile == -1)
			{
				perror(((t_redir *)(cur->content))->target);
				ft_close_all_pipes_fds(data, cmd);
				ft_clean_up(data);
				exit(EXIT_FAILURE);
			}
		}
		if (dup2(cmd->u_ast.cmd.infile, STDIN_FILENO) == -1)
		{
			ft_close_all_pipes_fds(data, cmd);
			error_exit("dup2 infile error", data);
		}
		if (cur->next)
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
		if (((t_redir *)(cur->content))->redir_type == R_APPEND)
			cmd->u_ast.cmd.outfile = open(((t_redir *)(cur->content))->target,
					O_CREAT | O_WRONLY | O_APPEND, 0644);
		else
			cmd->u_ast.cmd.outfile = open(((t_redir *)(cur->content))->target,
					O_CREAT | O_WRONLY | O_TRUNC, 0644);
		// write(1, &"c", 1);
		// printf("outfile:%s", ((t_redir *)(cur->content))->target);
		if (cmd->u_ast.cmd.outfile == -1)
		{
			perror(((t_redir *)(cur->content))->target);
			ft_close_all_pipes_fds(data, cmd);
			ft_clean_up(data);
			exit(EXIT_FAILURE);
		}
		if (dup2(cmd->u_ast.cmd.outfile, STDOUT_FILENO) == -1)
		{
			ft_close_all_pipes_fds(data, cmd);
			error_exit("dup2 outfile error", data);
		}
		if (cur->next)
			close(cmd->u_ast.cmd.outfile);
		cur = cur->next;
	}
}
