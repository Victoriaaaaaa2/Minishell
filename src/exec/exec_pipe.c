/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:36:26 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/21 13:04:25 by bkaras-g         ###   ########.fr       */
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

/*

	* At this moment this functions dups on every infile/outfile available (pipes or <infile

	* or >outfile). Keep it this way ? Or dup2 only once when the correct infile/outfile is
 * identified ?
 */
void	ft_dup(t_ast *cmd, t_data *data)
{
	if (cmd->u_ast.cmd.infile >= 0)
	{
		if (dup2(cmd->u_ast.cmd.infile, STDIN_FILENO) == -1)
		{
			ft_close_all_fds(data, cmd);
			error_exit("ft_dup: dup2 failed", data);
		}
	}
	if (cmd->u_ast.cmd.outfile >= 0)
	{
		if (dup2(cmd->u_ast.cmd.outfile, STDOUT_FILENO) == -1)
		{
			ft_close_all_fds(data, cmd);
			error_exit("ft_dup: dup2 failed", data);
		}
	}
	ft_open_dup_infiles(cmd, data);
	ft_open_dup_outfiles(cmd, data);
	ft_close_all_fds(data, cmd);
}

void	ft_print_pfd(t_list *pfd)
{
	while (pfd)
	{
		printf("pfd[0]: %d, ", ((t_pfd *)(pfd->content))->pfd[0]);
		printf("pfd[1]: %d\n", ((t_pfd *)(pfd->content))->pfd[1]);
		pfd = pfd->next;
	}
}

int	ft_exec_pipe(t_ast *ast, t_data *data, t_list *envp_list,
		int previous_pfd_write)
{
	t_list	*pfd;
	int		*pipefd;
	pid_t	left_pid;
	pid_t	right_pid;
	int		status;

	left_pid = -1;
	right_pid = -1;
	pipefd = malloc(sizeof(int) * 2);
	if (!pipefd)
		error_exit("ft_exec_pipe: malloc fail", data);
	if (pipe(pipefd) == -1)
		error_exit("ft_exec_pipe: pipe error", data);
	pfd = ft_lstnew(pipefd);
	if (!pfd)
		error_exit("ft_exec_pipe: malloc fail", data);
	ft_lstadd_back(&data->pfd_list, pfd);
	if (ast->u_ast.s_op.left->type == NODE_COMMAND)
	{
		left_pid = ft_fork_and_check(ast->u_ast.s_op.left, data);
		if (left_pid == 0)
		{
			ast->u_ast.s_op.left->u_ast.cmd.outfile = pipefd[1];
			ft_dup(ast->u_ast.s_op.left, data);
			execute(ast->u_ast.s_op.left->u_ast.cmd.argv, envp_list, data);
		}
	}
	else
		status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list,
				pipefd[1]);
	if (ast->u_ast.s_op.right->type == NODE_COMMAND)
	{
		right_pid = ft_fork_and_check(ast->u_ast.s_op.right, data);
		if (right_pid == 0)
		{
			ast->u_ast.s_op.right->u_ast.cmd.infile = pipefd[0];
			if (previous_pfd_write >= 0)
				ast->u_ast.s_op.right->u_ast.cmd.outfile = previous_pfd_write;
			ft_dup(ast->u_ast.s_op.right, data);
			execute(ast->u_ast.s_op.right->u_ast.cmd.argv, envp_list, data);
		}
	}
	if (previous_pfd_write == -1)
	{
		ft_close_all_fds(data, NULL);
		status = multi_wait(right_pid);
	}
	return (WEXITSTATUS(status));
}
