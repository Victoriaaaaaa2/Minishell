/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:34:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/30 15:35:42 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// static int	ft_ambiguous_redir(t_data *data, bool is_child)
// {

// 	if (is_child)
// 	{
// 		close(((int *)(pfd_cur->cont))[1]);
// 		ft_exit_msh(EXIT_FAILURE, NULL, data);
// 	}
// 	else
// 		return (EXIT_FAILURE);
// 	return (0);
// }

static int	ft_handle_open_file_err(t_data *data, t_list *cur, bool is_child)
{
	t_list	*pfd_cur;

	// ft_close_all_pipes_fds(data);
	pfd_cur = data->pfd_list;
	if (errno == ENOENT || errno == EACCES)
	{
		perror(((t_redir *)(cur->cont))->target);
		if (is_child)
		{
			close(((int *)(pfd_cur->cont))[1]);
			ft_exit_msh(EXIT_FAILURE, NULL, data);
		}
		else
			return (EXIT_FAILURE);
	}
	else
		ft_exit_msh(EXIT_FAILURE, "open() error", data);
	return (0);
}

int	ft_open_dup_infiles(t_ast *cmd, t_data *data, bool is_child)
{
	t_list	*cur;

	cur = cmd->u_ast.cmd.redirs_in;
	while (cur)
	{
		if (((t_redir *)(cur->cont))->redir_type != R_HEREDOC)
		{
			if (((t_redir *)(cur->cont))->target == NULL)
				return (ft_handle_open_file_err(data, cur, is_child));
			cmd->u_ast.cmd.infile = open(((t_redir *)(cur->cont))->target,
					O_RDONLY);
			if (cmd->u_ast.cmd.infile == -1)
				return (ft_handle_open_file_err(data, cur, is_child));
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
	return (0);
}

int	ft_open_dup_outfiles(t_ast *cmd, t_data *data, bool is_child)
{
	t_list	*cur;

	cur = cmd->u_ast.cmd.redirs_out;
	while (cur)
	{
		if (((t_redir *)(cur->cont))->target == NULL)
			return (ft_handle_open_file_err(data, cur, is_child));
		if (((t_redir *)(cur->cont))->redir_type == R_APPEND)
			cmd->u_ast.cmd.outfile = open(((t_redir *)(cur->cont))->target,
					O_CREAT | O_WRONLY | O_APPEND, 0644);
		else
			cmd->u_ast.cmd.outfile = open(((t_redir *)(cur->cont))->target,
					O_CREAT | O_WRONLY | O_TRUNC, 0644);
		if (cmd->u_ast.cmd.outfile == -1)
			return (ft_handle_open_file_err(data, cur, is_child));
		if (dup2(cmd->u_ast.cmd.outfile, STDOUT_FILENO) == -1)
		{
			ft_close_all_pipes_fds(data);
			ft_exit_msh(EXIT_FAILURE, "dup2 outfile error", data);
		}
		close(cmd->u_ast.cmd.outfile);
		cur = cur->next;
	}
	return (0);
}
