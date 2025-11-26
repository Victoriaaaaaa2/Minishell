/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 15:36:26 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/26 16:20:53 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

typedef struct s_exec_pipe
{
	int			*pipefd;
	int			previous_pfd_write;
	pid_t		right_pid;
}				t_exec_pipe;

void	ft_pipe(int *pipefd, t_data *data)
{
	if (pipe(pipefd) == -1)
		ft_exit_msh(EXIT_FAILURE, "pipe failed", data);
}

static pid_t	ft_fork_and_check(t_data *data)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		ft_close_all_pipes_fds(data);
		ft_exit_msh(EXIT_FAILURE, "fork failed", data);
	}
	return (pid);
}

int	ft_clear_and_wait(pid_t pid, t_data *data)
{
	int		status;
	int		last_status;
	pid_t	ret;

	ft_close_all_pipes_fds(data);
	ft_lstclear(&data->pfd_list, free);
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
			ft_close_all_pipes_fds(data);
			ft_exit_msh(EXIT_FAILURE, "ft_dup: dup2 failed", data);
		}
	}
	if (cmd->u_ast.cmd.outfile >= 0)
	{
		if (dup2(cmd->u_ast.cmd.outfile, STDOUT_FILENO) == -1)
		{
			ft_close_all_pipes_fds(data);
			ft_exit_msh(EXIT_FAILURE, "ft_dup: dup2 failed", data);
		}
	}
	ft_close_all_pipes_fds(data);
	ft_open_dup_infiles(cmd, data, true);
	ft_open_dup_outfiles(cmd, data, true);
}

static t_list	*ft_init_pipe(t_exec_pipe *pipe_data, t_data *data,
		int previous_pfd_write)
{
	t_list	*pfd;

	pipe_data->right_pid = -1;
	pipe_data->previous_pfd_write = previous_pfd_write;
	pipe_data->pipefd = malloc(sizeof(int) * 2);
	if (!pipe_data->pipefd)
		ft_exit_msh(EXIT_FAILURE, "ft_exec_pipe: malloc fail", data);
	pfd = ft_lstnew(pipe_data->pipefd);
	if (!pfd)
	{
		ft_close_all_pipes_fds(data);
		free(pipe_data->pipefd);
		ft_exit_msh(EXIT_FAILURE, "ft_exec_pipe: malloc fail", data);
	}
	if (pipe(pipe_data->pipefd) == -1)
	{
		ft_close_all_pipes_fds(data);
		free(pipe_data->pipefd);
		free(pfd);
		ft_exit_msh(EXIT_FAILURE, "ft_exec_pipe: pipe error", data);
	}
	ft_lstadd_back(&data->pfd_list, pfd);
	return (pfd);
}

static void	ft_exec_left(t_ast *ast, t_data *data, int *pipefd,
		t_list *envp_list)
{
	pid_t	left_pid;
	t_ast	*left;

	left_pid = -1;
	left_pid = ft_fork_and_check(data);
	if (left_pid == 0)
	{
		ft_expand_ast(ast->u_ast.s_op.left, data);
		left = ast->u_ast.s_op.left;
		left->u_ast.cmd.outfile = pipefd[1];
		ft_dup(left, data);
		ast->u_ast.s_op.left = NULL;
		ft_free_ast(&data->ast);
		data->ast = left;
		ft_setsig_child();
		if (left->u_ast.cmd.argv[0] && ft_is_builtin(left->u_ast.cmd.argv[0]))
			ft_exec_builtin_with_redirs(left, data, envp_list, 1);
		ft_exec_in_child(left->u_ast.cmd.argv, envp_list, data);
	}
}

static void	ft_exec_right(t_ast *ast, t_data *data, t_list *envp_list,
		t_exec_pipe *pipe_data)
{
	t_ast	*right;

	ft_expand_ast(ast->u_ast.s_op.right, data);
	pipe_data->right_pid = ft_fork_and_check(data);
	if (pipe_data->right_pid == 0)
	{
		ft_expand_ast(ast->u_ast.s_op.right, data);
		right = ast->u_ast.s_op.right;
		right->u_ast.cmd.infile = pipe_data->pipefd[0];
		if (pipe_data->previous_pfd_write >= 0)
			right->u_ast.cmd.outfile = pipe_data->previous_pfd_write;
		ft_dup(right, data);
		ast->u_ast.s_op.right = NULL;
		ft_free_ast(&data->ast);
		data->ast = right;
		ft_setsig_child();
		if (right->u_ast.cmd.argv[0] && ft_is_builtin(right->u_ast.cmd.argv[0]))
			ft_exec_builtin_with_redirs(right, data, envp_list, 1);
		ft_exec_in_child(right->u_ast.cmd.argv, envp_list, data);
	}
}

int	ft_exec_pipe(t_ast *ast, t_data *data, t_list *envp_list,
		int previous_pfd_write)
{
	t_list		*pfd;
	int			status;
	t_exec_pipe	pipe_data;

	pfd = ft_init_pipe(&pipe_data, data, previous_pfd_write);
	if (ast->u_ast.s_op.left->type == NODE_COMMAND)
		ft_exec_left(ast, data, pipe_data.pipefd, envp_list);
	else
		status = ft_exec_pipe(ast->u_ast.s_op.left, data, envp_list,
				pipe_data.pipefd[1]);
	if (ast->u_ast.s_op.right->type == NODE_COMMAND)
		ft_exec_right(ast, data, envp_list, &pipe_data);
	if (pipe_data.previous_pfd_write == -1)
		status = ft_clear_and_wait(pipe_data.right_pid, data);
	return (status);
}
