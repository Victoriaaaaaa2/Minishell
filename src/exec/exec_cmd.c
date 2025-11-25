/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 11:53:58 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/17 16:21:48 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_is_builtin(char *s)
{
	if (!ft_strncmp(s, "echo", 5))
		return (1);
	if (!ft_strncmp(s, "cd", 3))
		return (1);
	if (!ft_strncmp(s, "pwd", 4))
		return (1);
	if (!ft_strncmp(s, "export", 7))
		return (1);
	if (!ft_strncmp(s, "unset", 6))
		return (1);
	if (!ft_strncmp(s, "env", 4))
		return (1);
	if (!ft_strncmp(s, "exit", 5))
		return (1);
	return (0);
}

int	ft_save_fds(int saved[2], t_data *data)
{
	saved[0] = dup(STDIN_FILENO);
	saved[1] = dup(STDOUT_FILENO);
	if (saved[0] == -1 || saved[1] == -1)
	{
		if (saved[0] != -1)
			close(saved[0]);
		if (saved[1] != -1)
			close(saved[1]);
		ft_exit_msh(EXIT_FAILURE, "dup error in save_fds", data);
	}
	return (0);
}

void	ft_restore_fds(int saved[2], t_data *data)
{
	if (saved[0] != -1)
	{
		if (dup2(saved[0], STDIN_FILENO) == -1)
		{
			ft_close_fds(saved[0], saved[1]);
			ft_exit_msh(EXIT_FAILURE, "dup2 error in restore_fds", data);
		}
		close(saved[0]);
	}
	if (saved[1] != -1)
	{
		if (dup2(saved[1], STDOUT_FILENO) == -1)
		{
			ft_close_fds(saved[0], saved[1]);
			ft_exit_msh(EXIT_FAILURE, "dup2 error in restore_fds", data);
		}
		close(saved[1]);
	}
}

int	run_builtin(t_ast *ast, t_data *data, t_list *envp_list, int is_child)
{
	int		argc;
	char	**argv;

	argc = ast->u_ast.cmd.argc;
	argv = ast->u_ast.cmd.argv;
	if (!ft_strncmp(argv[0], "echo", 5))
		return (ft_echo_builtin(argv));
	if (!ft_strncmp(argv[0], "cd", 3))
		return (ft_cd_builtin(argc, argv, envp_list, data));
	if (!ft_strncmp(argv[0], "pwd", 4))
		return (ft_pwd_builtin(data));
	if (!ft_strncmp(argv[0], "export", 7))
		return (ft_export_builtin(argv, data));
	if (!ft_strncmp(argv[0], "unset", 6))
		return (ft_unset_builtin(argv, &data->envp_list, data));
	if (!ft_strncmp(argv[0], "env", 4))
		return (ft_env_builtin(argc, envp_list));
	if (!ft_strncmp(argv[0], "exit", 5))
		return (ft_exit_builtin(argc, argv, data, is_child));
	return (0);
}

int	ft_exec_builtin_with_redirs(t_ast *ast, t_data *data, t_list *envp_list,
		int is_child)
{
	int	saved[2];
	int	status;

	if (!is_child)
	{
		if (ft_strncmp(ast->u_ast.cmd.argv[0], "exit", 5))
			ft_save_fds(saved, data);
		if (ft_open_dup_infiles(ast, data, false) != 0
			|| ft_open_dup_outfiles(ast, data, false) != 0)
			return (ft_restore_fds(saved, data), EXIT_FAILURE);
	}
	status = run_builtin(ast, data, envp_list, is_child);
	if (!is_child && ft_strncmp(ast->u_ast.cmd.argv[0], "exit", 5))
		ft_restore_fds(saved, data);
	if (is_child)
	{
		ft_clean_up(data);
		exit(status);
	}
	return (status);
}

int	convert_exit_status(int status, t_data *data)
{
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
	{
		data->signal_received = 128 + WTERMSIG(status);
		return (128 + WTERMSIG(status));
	}
	else if (WIFSTOPPED(status))
		return (WSTOPSIG(status));
	else // normally, this will never be reached
		return (WEXITSTATUS(status));
}

int	ft_exec_cmd(t_ast *ast, t_data *data, t_list *envp_list)
{
	pid_t	pid;

	ft_expand_ast(ast, data);
	if (ast->u_ast.cmd.argv[0] && !ft_strncmp(ast->u_ast.cmd.argv[0], "cd", 3)
		&& ast->u_ast.cmd.argv[1] && !ft_strncmp(ast->u_ast.cmd.argv[1],
			"$HOME", 6) && !ft_getenv("HOME", envp_list, data))
	{
		ft_putendl_fd("Minishell: cd : HOME not set", 2);
		return (1);
	}
	if (ast->u_ast.cmd.argv[0] && ft_is_builtin(ast->u_ast.cmd.argv[0]))
		return (ft_exec_builtin_with_redirs(ast, data, envp_list, 0));
	pid = fork();
	if (pid == -1)
		ft_exit_msh(EXIT_FAILURE, "fork error in ft_exec_cmd", data);
	if (pid == 0)
	{
		ft_setsig_child();
		ft_open_dup_infiles(ast, data, true);
		ft_open_dup_outfiles(ast, data, true);
		ft_exec_in_child(ast->u_ast.cmd.argv, envp_list, data);
	}
	else
	{
		waitpid(pid, &data->status, 0);
		data->status = convert_exit_status(data->status, data);
	}
	return (data->status);
}
