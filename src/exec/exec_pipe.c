/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:36:26 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/17 16:41:12 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_close_fds(int fd_in, int fd_out)
{
	if (fd_in != -1)
		close(fd_in);
	if (fd_out != -1)
		close(fd_out);
}

pid_t	ft_pipe_and_fork(int *pipefd, t_data *data)
{
	pid_t	pid;

	if (pipe(pipefd) == -1)
		error_exit("pipe failed", data);
	pid = fork();
	if (pid == -1)
	{
		ft_close_fds(pipefd[0], pipefd[1]);
		error_exit("fork failed", data);
	}
	return (pid);
}

pid_t	ft_fork_and_check(int *pipefd, t_data *data)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		ft_close_fds(pipefd[0], pipefd[1]);
		error_exit("fork failed", data);
	}
	return (pid);
}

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

void	ft_redirect_and_exec_cmd(t_ast *ast, t_data *data, t_list *envp_list)
{
	ft_open_all_infiles(ast, data);
	ft_open_all_outfiles(ast, data);
	if (ast->u_ast.cmd.infile != -1)
	{
		if (dup2(ast->u_ast.cmd.infile, STDIN_FILENO) == -1)
		{
			ft_close_fds(ast->u_ast.cmd.infile, ast->u_ast.cmd.outfile);
			error_exit("dup2 infile error", data);
		}
		close(ast->u_ast.cmd.infile);
	}
	if (ast->u_ast.cmd.outfile != -1)
	{
		if (dup2(ast->u_ast.cmd.outfile, STDOUT_FILENO) == -1)
		{
			ft_close_fds(ast->u_ast.cmd.infile, ast->u_ast.cmd.outfile);
			error_exit("dup2 outfile error", data);
		}
		close(ast->u_ast.cmd.outfile);
	}
	execute(ast->u_ast.cmd.argv, envp_list, data);
}

int	ft_exec_pipe(t_ast *ast, t_data *data, t_list *envp_list)
{
	int		pipefd[2];
	pid_t	left_pid;
	pid_t	right_pid;
	int		status;

	left_pid = ft_pipe_and_fork(pipefd, data);
	if (left_pid == 0)
	{
		if (dup2(pipefd[1], STDOUT_FILENO) == -1)
		{
			ft_close_fds(pipefd[0], pipefd[1]);
			error_exit("dup2 pipe write failed", data);
		}
		ft_close_fds(pipefd[0], pipefd[1]);
		if (ast->u_ast.s_op.left->type == NODE_COMMAND)
			ft_redirect_and_exec_cmd(ast->u_ast.s_op.left, data, envp_list);
		else
		{
			status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list);
			exit(status);
		}
	}
	right_pid = ft_fork_and_check(pipefd, data);
	if (right_pid == 0)
	{
		if (dup2(pipefd[0], STDIN_FILENO) == -1)
		{
			ft_close_fds(pipefd[0], pipefd[1]);
			error_exit("dup2 pipe read failed", data);
		}
		ft_close_fds(pipefd[0], pipefd[1]);
		if (ast->u_ast.s_op.right->type == NODE_COMMAND)
			ft_redirect_and_exec_cmd(ast->u_ast.s_op.right, data, envp_list);
		else
		{
			status = ft_recursive_exec(ast->u_ast.s_op.right, data, envp_list);
			exit(status);
		}
	}
	ft_close_fds(pipefd[0], pipefd[1]);
	waitpid(left_pid, NULL, 0);
	waitpid(right_pid, &status, 0);
	return (WEXITSTATUS(status));
}
