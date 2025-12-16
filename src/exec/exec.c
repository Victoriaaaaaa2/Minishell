/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 16:57:59 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/12/16 11:05:15 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	ft_exec_and(t_ast *ast, t_data *data, t_list *envp_list)
{
	int	left_status;

	left_status = 0;
	// left_status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list, -1);
	left_status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list);
	if (left_status == 0)
		return (ft_recursive_exec(ast->u_ast.s_op.right, data, envp_list));
		// return (ft_recursive_exec(ast->u_ast.s_op.right, data, envp_list, -1));
	return (left_status);
}

static int	ft_exec_or(t_ast *ast, t_data *data, t_list *envp_list)
{
	int	left_status;

	left_status = 0;
	// left_status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list, -1);
	left_status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list);
	if (left_status != 0)
		// return (ft_recursive_exec(ast->u_ast.s_op.right, data, envp_list, -1));
		return (ft_recursive_exec(ast->u_ast.s_op.right, data, envp_list));
	return (left_status);
}

int pipe_exec(t_ast *ast, t_data *data, t_list *envp_list);

// int	ft_recursive_exec(t_ast *ast, t_data *data, t_list *envp_list,
// 		int previous_pfd_write)
int	ft_recursive_exec(t_ast *ast, t_data *data, t_list *envp_list)
{
	if (!data->ast)
		return (0);
	if (ast->type == NODE_AND)
		return (ft_exec_and(ast, data, envp_list));
	if (ast->type == NODE_OR)
		return (ft_exec_or(ast, data, envp_list));
	// if (ast->type == NODE_PIPE)
	// 	return (ft_exec_pipe(ast, data, envp_list, previous_pfd_write));
	if (ast->type == NODE_PIPE)
		return (pipe_exec(ast, data, envp_list));
	if (ast->type == NODE_COMMAND)
		return (ft_exec_cmd(ast, data, envp_list));
	return (0);
}

int pipe_exec(t_ast *ast, t_data *data, t_list *envp_list)
{
	int status;
	int pipe_fd[2];
	pipe(pipe_fd);

	int pid1 = fork();
	if (pid1 == 0)
	{
		close(pipe_fd[0]);
		dup2(pipe_fd[1], STDOUT_FILENO);
		close(pipe_fd[1]);
		status = ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list);
		ft_clean_up(data);
		exit(status);
	}
	close(pipe_fd[1]);

	int pid2 = fork();
	if (pid2 == 0)
	{
		dup2(pipe_fd[0], STDIN_FILENO);
		close(pipe_fd[0]);
		status = ft_recursive_exec(ast->u_ast.s_op.right, data, envp_list);
		ft_clean_up(data);
		exit(status);
	}
	close(pipe_fd[0]);

	waitpid(pid1, NULL, 0);
	waitpid(pid2, &status, 0);

	dprintf(2, "status: %d\n", WEXITSTATUS(status));

	return (WEXITSTATUS(status));
}

// int pipe_exec(t_ast *ast, t_data *data, t_list *envp_list) {
// 	int pipe_fd[2];
// 	pipe(pipe_fd);

// 	int stdout = dup(STDOUT_FILENO);
// 	dup2(pipe_fd[1], STDOUT_FILENO);
// 	close(pipe_fd[1]);
// 	ft_recursive_exec(ast->u_ast.s_op.left, data, envp_list);
// 	dup2(stdout, STDOUT_FILENO);
// 	close(stdout);

// 	int stdin = dup(STDIN_FILENO);
// 	dup2(pipe_fd[0], STDIN_FILENO);
// 	close(pipe_fd[0]);
// 	int status = ft_recursive_exec(ast->u_ast.s_op.right, data, envp_list);
// 	dup2(stdin, STDIN_FILENO);
// 	close(stdin);

// 	dprintf(2, "status: %d\n", status);

// 	return (status);
// }
