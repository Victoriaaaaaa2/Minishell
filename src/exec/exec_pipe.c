/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:36:26 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/02 18:29:51 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_pipe(int *pipefd, t_data *data)
{
	if (pipe(pipefd) == -1)
		error_exit(EXIT_FAILURE, "pipe failed", data);
}

pid_t	ft_fork_and_check(t_ast *ast, t_data *data)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		ft_close_all_pipes_fds(data, ast);
		error_exit(EXIT_FAILURE, "fork failed", data);
	}
	return (pid);
}

int	convert_exit_status(int status, t_data *data);

int	multi_wait(pid_t pid, t_data *data)
{
	int		status;
	int		last_status;
	pid_t	ret;

	last_status = EXIT_FAILURE;
	ret = waitpid(-1, &status, 0);
	while (ret > 0)
	{
		if (ret == pid)
			last_status = convert_exit_status(status, data);
		else if (WIFSIGNALED(status))
			data->signal_received = 128 + WTERMSIG(status);
		ret = waitpid(-1, &status, 0);
	}
	return (last_status);
}

void	ft_dup(t_ast *cmd, t_data *data)
{
	if (cmd->u_ast.cmd.infile >= 0)
	{
		if (dup2(cmd->u_ast.cmd.infile, STDIN_FILENO) == -1)
		{
			ft_close_all_pipes_fds(data, cmd);
			error_exit(EXIT_FAILURE, "ft_dup: dup2 failed", data);
		}
	}
	if (cmd->u_ast.cmd.outfile >= 0)
	{
		if (dup2(cmd->u_ast.cmd.outfile, STDOUT_FILENO) == -1)
		{
			ft_close_all_pipes_fds(data, cmd);
			error_exit(EXIT_FAILURE, "ft_dup: dup2 failed", data);
		}
	}
	ft_close_fds(cmd->u_ast.cmd.infile, cmd->u_ast.cmd.outfile);
	ft_open_dup_infiles(cmd, data);
	ft_open_dup_outfiles(cmd, data);
	ft_close_all_pipes_fds(data, cmd);
}

// void	ft_print_pfd(t_list *pfd)
// {
// 	while (pfd)
// 	{
// 		printf("pfd[0]: %d, ", ((t_pfd *)(pfd->content))->pfd[0]);
// 		printf("pfd[1]: %d\n", ((t_pfd *)(pfd->content))->pfd[1]);
// 		pfd = pfd->next;
// 	}
// }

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
		error_exit(EXIT_FAILURE, "ft_exec_pipe: malloc fail", data);
	pfd = ft_lstnew(pipefd);
	if (!pfd)
	{
		ft_close_fds(pipefd[0], pipefd[1]);
		ft_close_all_pipes_fds(data, ast);
		free(pipefd);
		error_exit(EXIT_FAILURE, "ft_exec_pipe: malloc fail", data);
	}
	if (pipe(pipefd) == -1)
	{
		ft_close_all_pipes_fds(data, ast);
		free(pipefd);
		free(pfd);
		error_exit(EXIT_FAILURE, "ft_exec_pipe: pipe error", data);
	}
	ft_lstadd_back(&data->pfd_list, pfd);
	// if (previous_pfd_write == -1)
	// 	ft_setsig_parent();
	if (ast->u_ast.s_op.left->type == NODE_COMMAND)
	{
		ft_expand_ast(ast->u_ast.s_op.left, data);
		left_pid = ft_fork_and_check(ast->u_ast.s_op.left, data);
		if (left_pid == 0)
		{
			ft_setsig_child();
			ast->u_ast.s_op.left->u_ast.cmd.outfile = pipefd[1];
			ft_dup(ast->u_ast.s_op.left, data);
			if (ast->u_ast.s_op.left->u_ast.cmd.argv[0] && ft_is_builtin(ast->u_ast.s_op.left->u_ast.cmd.argv[0]))
				ft_exec_builtin_with_redirs(ast->u_ast.s_op.left, data, envp_list, 1);
			execute(ast->u_ast.s_op.left->u_ast.cmd.argv, envp_list, data);
		}
	}
	else
		status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list,
				pipefd[1]);
	if (ast->u_ast.s_op.right->type == NODE_COMMAND)
	{
		ft_expand_ast(ast->u_ast.s_op.right, data);
		right_pid = ft_fork_and_check(ast->u_ast.s_op.right, data);
		if (right_pid == 0)
		{
			ft_setsig_child();
			ast->u_ast.s_op.right->u_ast.cmd.infile = pipefd[0];
			if (previous_pfd_write >= 0)
				ast->u_ast.s_op.right->u_ast.cmd.outfile = previous_pfd_write;
			ft_dup(ast->u_ast.s_op.right, data);
			if (ast->u_ast.s_op.right->u_ast.cmd.argv[0] && ft_is_builtin(ast->u_ast.s_op.right->u_ast.cmd.argv[0]))
				ft_exec_builtin_with_redirs(ast->u_ast.s_op.right, data, envp_list, 1);
			execute(ast->u_ast.s_op.right->u_ast.cmd.argv, envp_list, data);
		}
	}
	if (previous_pfd_write == -1)
	{
		ft_close_all_pipes_fds(data, NULL);
		status = multi_wait(right_pid, data);
		// ft_setsig_main_process();
	}
	// printf("status: %d\n", status);
	return (status);
}
