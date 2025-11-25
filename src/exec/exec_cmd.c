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

/**
 * execute - Execute a command in a child, described by an argv-style argument array.
 *
 * @cmd_args: NULL-terminated array of argument strings. cmd_args[0] is the command
 *            name or path. The array and its strings are owned by the caller.
 * @envp_list: Linked list of environment entries (t_list) representing the current
 *            environment; used to construct the environment passed to execve.
 * @data: Pointer to the shell runtime/state (t_data) containing information such as
 *        redirections, pipes, file descriptors, builtin handlers, and storage for
 *        the last exit status and other global shell state.
 *
 * Description:
 *   Execute the command specified by cmd_args using the provided environment and
 *   shell state.
 *
 * Error handling and assumptions:
 *   - Errors (exec failures, permission errors, command not found, etc.) are
 *     handled by ft_handle_exec_error and the exit code is stored in data->status.
 *   - Caller must ensure cmd_args is a valid NULL-terminated array and envp_list
 *     and data are non-NULL as required by the implementation.
 */
void	ft_exec_in_child(char **cmd_args, t_list *envp_list, t_data *data)
{
	char	*cmd_path;
	char	**envp_array;
	struct stat	st;

	envp_array = NULL;
	if (!cmd_args || !cmd_args[0])
	{
		ft_clean_up(data);
		exit(0); //original Bash behavior
	}
	if (!cmd_args[0][0])
	{
		errno = ENOENT;
		ft_handle_exec_error(data, NULL, envp_array);
	}
	cmd_path = ft_get_cmd_path(cmd_args[0], envp_list, data);
	if (!cmd_path)
		ft_handle_exec_error(data, cmd_path, envp_array);
	else if (stat(cmd_path, &st) == 0 && S_ISDIR(st.st_mode))
    {
        errno = EISDIR;
        ft_handle_exec_error(data, cmd_path, envp_array);
    }
	envp_array = ft_list_to_array(envp_list, data);
	if (!envp_array)
	{
		free(cmd_path);
		ft_exit_msh(EXIT_FAILURE, "execute: malloc failed", data);
	}
	execve(cmd_path, cmd_args, envp_array);
	ft_handle_exec_error(data, cmd_path, envp_array);
}
