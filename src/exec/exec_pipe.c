/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:36:26 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/05 21:18:58 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// int	open_outfile(char *((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target, int is_heredoc)
// {
// 	int	outfile;

// 	if (is_heredoc)
// 		outfile = open(((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target, O_CREAT | O_WRONLY | O_APPEND, 0644);
// 	else
// 		outfile = open(((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target, O_CREAT | O_WRONLY | O_TRUNC, 0644);
// 	return (outfile);
// }

void	close_fds(int fd_in, int fd_out)
{
	if (fd_in != -1)
		close(fd_in);
	if (fd_out != -1)
		close(fd_out);
}

void	child_process(int fd_in, int fd_out, t_data *data, char **envp)
{
	if (fd_in == -1)
	{
		close(fd_out);
		exit(1);
	}
	if (fd_out == -1)
	{
		close(fd_in);
		exit(1);
	}
	if (dup2(fd_in, STDIN_FILENO) == -1)
	{
		close_fds(fd_in, fd_out);
		error_exit("dup2 pipe read\n", data);
	}
	if (dup2(fd_out, STDOUT_FILENO) == -1)
	{
		close_fds(fd_in, fd_out);
		error_exit("dup2 pipe write\n", data);
	}
	close_fds(fd_in, fd_out);
	execute(((t_redir *)(cmd->u_ast.cmd.redirs_in->content))->target, envp);
}

// void	parsing(int argc, char **argv, char **envp, int is_heredoc)
// {
// 	int		i;
// 	int		infile_fd;
// 	int		outfile_fd;

// 	i = 2 + is_heredoc;
// 	infile_fd = -1;
// 	if (!is_heredoc)
// 		infile_fd = open(argv[1], O_RDONLY);
// 	outfile_fd = open(argv[argc - 1], O_WRONLY);
// 	while (i < argc - 1)
// 	{
// 		if ((i == 2 + is_heredoc && !is_heredoc && infile_fd == -1)
// 			|| (i == argc - 2 && outfile_fd == -1))
// 			i++;
// 		else
// 		{
// 			check_cmd(argv[i], envp);
// 			i++;
// 		}
// 	}
// 	if (infile_fd != -1)
// 		close(infile_fd);
// 	if (outfile_fd != -1)
// 		close(outfile_fd);
// }

pid_t	pipe_and_fork(int *pipefd, int prev_fd, t_data *data)
{
	pid_t	pid;

	if (pipe(pipefd) == -1)
	{
		close(prev_fd);
		error_exit("pipe failed\n");
	}
	pid = fork();
	if (pid == -1)
	{
		close(prev_fd);
		close_fds(pipefd[0], pipefd[1]);
		error_exit("fork failed\n", data);
	}
	return (pid);
}

void	parent(int *pipefd, int *prev_fd)
{
	close(pipefd[1]);
	if (*prev_fd != -1)
		close(*prev_fd);
	*prev_fd = pipefd[0];
}

pid_t	fork_and_check(int *pipefd, t_data *data)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		close_fds(pipefd[0], pipefd[1]);
		error_exit("fork\n", data);
	}
	return (pid);
}

int	multi_wait(pid_t pid)
{
	int		status;
	int		last_status;
	pid_t	ret;

	last_status = EXIT_FAILURE;
	ret = waitpid(-1, &status, 0);
	while (ret > 0)
	{
		if (ret == pid)
		{
			if (WIFEXITED(status))
				last_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				last_status = 128 + WTERMSIG(status);
		}
		ret = waitpid(-1, &status, 0);
	}
	return (last_status);
}

int	exec_pipe(t_ast *ast, t_data *data, char **argv, char **envp, int is_heredoc)
{
	int		pipefd[2];
	int		prev_fd;
	pid_t	left_pid;
	pid_t	right_pid;

	// open_infile(argv, is_heredoc);
	// open_outfile(argv[argc - 1], is_heredoc);
	left_pid = pipe_and_fork(pipefd, prev_fd, data);
	if (left_pid == 0)
	{
		close(pipefd[0]);
		child_process(prev_fd, pipefd[1], argv[i], envp);
	}
	parent(pipefd, &prev_fd);
	// open_outfile(argv[argc - 1], is_heredoc);
	right_pid = fork_and_check(pipefd, data);
	if (right_pid == 0)
		child_process(prev_fd, outfile, argv[argc - 2], envp);
	close_fds(prev_fd, outfile);
	return (multi_wait(pid));
}
