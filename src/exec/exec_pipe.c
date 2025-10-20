/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:36:26 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/20 17:15:42 by bkaras-g         ###   ########.fr       */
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

void	ft_pipe(int *pipefd, t_data *data)
{
	if (pipe(pipefd) == -1)
		error_exit("pipe failed", data);
}

pid_t	ft_fork_and_check(t_ast *ast, t_data *data)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		ft_close_all_fds(data, ast);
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

// int	ft_exec_pipe(t_ast *ast, t_data *data, t_list *envp_list)
// {
// 	int		pipefd[2];
// 	pid_t	left_pid;
// 	pid_t	right_pid;
// 	int		status;

// 	// ft_pipe(pipefd, data);
// 	if (pipe(pipefd) == -1)
// 		error_exit("pipe failed", data);
// 	if (left_pid == 0)
// 	{
// 		if (dup2(pipefd[1], STDOUT_FILENO) == -1)
// 		{
// 			ft_close_fds(pipefd[0], pipefd[1]);
// 			error_exit("dup2 pipe write failed", data);
// 		}
// 		ft_close_fds(pipefd[0], pipefd[1]);
// 		if (ast->u_ast.s_op.left->type == NODE_COMMAND)
// 			execute(ast->u_ast.s_op.left, ast->u_ast.s_op.left->u_ast.cmd.argv,
				// envp_list, data);
// 		else
// 		{
// 			status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list);
// 			exit(status);
// 		}
// 	}
// 	right_pid = ft_fork_and_check(pipefd, data);
// 	if (right_pid == 0)
// 	{
// 		if (dup2(pipefd[0], STDIN_FILENO) == -1)
// 		{
// 			ft_close_fds(pipefd[0], pipefd[1]);
// 			error_exit("dup2 pipe read failed", data);
// 		}
// 		ft_close_fds(pipefd[0], pipefd[1]);
// 		if (ast->u_ast.s_op.right->type == NODE_COMMAND)
// 			execute(ast->u_ast.s_op.right,
				// ast->u_ast.s_op.right->u_ast.cmd.argv, envp_list, data);
// 		else
// 		{
// 			status = ft_recursive_exec(ast->u_ast.s_op.right, data, envp_list);
// 			exit(status);
// 		}
// 	}
// 	ft_close_fds(pipefd[0], pipefd[1]);
// 	waitpid(left_pid, NULL, 0);
// 	waitpid(right_pid, &status, 0);
// 	return (WEXITSTATUS(status));
// }

int	ft_exec_pipe(t_ast *ast, t_data *data, t_list *envp_list)
{
	t_list	*pfd;
	int		pipefd[2];
	pid_t	pid;

	if (pipe(pipefd) == -1)
		error_exit("ft_exec_pipe: pipe error", data);
	pfd = ft_lstnew(pipefd);
	if (!pfd)
		error_exit("ft_exec_pipe: malloc fail", data);
	ft_lstadd_back(&data->pfd_list, pfd);
	if (ast->u_ast.s_op.left->type == NODE_COMMAND)
	{
		pid = ft_fork_and_check(ast, data);
		if (pid == 0)
		{
			ast->u_ast.s_op.left->u_ast.cmd.outfile = pipefd[1];
			ft_dup(ast->u_ast.s_op.left, data);
			execute(ast->u_ast.s_op.left, ast->u_ast.s_op.left->u_ast.cmd.argv,
				envp_list, data);
		}

	}
}

void	ft_dup(t_ast *cmd, t_data *data)
{
	ft_open_all_infiles(cmd, data);
	ft_open_all_outfiles(cmd, data);
	if (cmd->u_ast.s_op.left->u_ast.cmd.infile >= 0)
	{
		if (dup2(cmd->u_ast.s_op.left->u_ast.cmd.infile, STDIN_FILENO) == -1)
		{
			ft_close_all_fds(data, cmd);
			error_exit("ft_dup: dup2 failed", data);
		}
	}
	if (cmd->u_ast.s_op.left->u_ast.cmd.outfile >= 0)
	{
		if (dup2(cmd->u_ast.s_op.left->u_ast.cmd.outfile, STDOUT_FILENO) == -1)
		{
			ft_close_all_fds(data, cmd);
			error_exit("ft_dup: dup2 failed", data);
		}
	}
	ft_close_all_fds(data, cmd);
}
