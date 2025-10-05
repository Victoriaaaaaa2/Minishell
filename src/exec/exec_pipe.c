/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:36:26 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/05 18:26:54 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	open_infile(t_ast *cmd, t_data *data)
{
	while (cmd->u_ast.cmd.redirs_in)
	{
		if (((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->redir_type == HEREDOC)
			cmd->u_ast.cmd.infile = open(".heredoc.temp", O_RDONLY);
		else
		{
			cmd->u_ast.cmd.infile =
				open(((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target, O_RDONLY);
			if (cmd->u_ast.cmd.infile == -1)
			{
				perror(((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target);
				error_exit("", data);
			}
		}
		cmd->u_ast.cmd.redirs_in = cmd->u_ast.cmd.redirs_in->next;
	}
}

void	check_outfile(t_ast *cmd, t_data *data)
{
	while (cmd->u_ast.cmd.redirs_out)
	{
		if (((t_redir *)(cmd->u_ast.cmd.redirs_out->content))->redir_type == REDIR_APPEND)
			cmd->u_ast.cmd.outfile = open(((t_redir *)(cmd->u_ast.cmd.redirs_out->content))->target, O_CREAT | O_WRONLY | O_APPEND, 0644);
		else
			cmd->u_ast.cmd.outfile = open(((t_redir *)(cmd->u_ast.cmd.redirs_out->content))->target, O_CREAT | O_WRONLY | O_TRUNC, 0644);
		if (cmd->u_ast.cmd.outfile == -1)
		{
			perror(((t_redir *)(cmd->u_ast.cmd.redirs_out->content))->target);
			error_exit("", data);
		}
		else
			close(cmd->u_ast.cmd.outfile);
		cmd->u_ast.cmd.redirs_out = cmd->u_ast.cmd.redirs_out->next;
	}
}

// int	open_outfile(char *((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target, int is_heredoc)
// {
// 	int	outfile;

// 	if (is_heredoc)
// 		outfile = open(((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target, O_CREAT | O_WRONLY | O_APPEND, 0644);
// 	else
// 		outfile = open(((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target, O_CREAT | O_WRONLY | O_TRUNC, 0644);
// 	return (outfile);
// }

// void	child_process(int fd_in, int fd_out, char *((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target, char **envp)
// {
// 	if (fd_in == -1)
// 	{
// 		close(fd_out);
// 		exit(1);
// 	}
// 	if (fd_out == -1)
// 	{
// 		close(fd_in);
// 		exit(1);
// 	}
// 	if (dup2(fd_in, STDIN_FILENO) == -1)
// 	{
// 		close_fds(fd_in, fd_out);
// 		error_exit("dup2 pipe read\n");
// 	}
// 	if (dup2(fd_out, STDOUT_FILENO) == -1)
// 	{
// 		close_fds(fd_in, fd_out);
// 		error_exit("dup2 pipe write\n");
// 	}
// 	close_fds(fd_in, fd_out);
// 	execute(((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target, envp);
// }

// int	multi_wait(pid_t pid)
// {
// 	int		status;
// 	int		last_status;
// 	pid_t	ret;

// 	last_status = EXIT_FAILURE;
// 	ret = waitpid(-1, &status, 0);
// 	while (ret > 0)
// 	{
// 		if (ret == pid)
// 		{
// 			if (WIFEXITED(status))
// 				last_status = WEXITSTATUS(status);
// 			else if (WIFSIGNALED(status))
// 				last_status = 128 + WTERMSIG(status);
// 		}
// 		ret = waitpid(-1, &status, 0);
// 	}
// 	return (last_status);
// }