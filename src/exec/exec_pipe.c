/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:36:26 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/04 15:36:51 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	open_infile(char **argv, int is_heredoc)
{
	int	infile;

	if (is_heredoc)
		infile = write_temp(argv);
	else
		infile = open(argv[1], O_RDONLY);
	if (infile == -1)
		perror(argv[1]);
	return (infile);
}

void	check_outfile(char *argv, int is_heredoc)
{
	int	outfile;

	if (is_heredoc)
		outfile = open(argv, O_CREAT | O_WRONLY | O_APPEND, 0644);
	else
		outfile = open(argv, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (outfile == -1)
		perror(argv);
	else
		close(outfile);
}

int	open_outfile(char *argv, int is_heredoc)
{
	int	outfile;

	if (is_heredoc)
		outfile = open(argv, O_CREAT | O_WRONLY | O_APPEND, 0644);
	else
		outfile = open(argv, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	return (outfile);
}

void	child_process(int fd_in, int fd_out, char *argv, char **envp)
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
		error_exit("dup2 pipe read\n");
	}
	if (dup2(fd_out, STDOUT_FILENO) == -1)
	{
		close_fds(fd_in, fd_out);
		error_exit("dup2 pipe write\n");
	}
	close_fds(fd_in, fd_out);
	execute(argv, envp);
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