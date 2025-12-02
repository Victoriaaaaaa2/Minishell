/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 14:04:06 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/12/02 11:53:31 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_handle_exec_error(t_data *data, char *cmd_path, char **envp_array)
{
	if (envp_array)
		free_split(envp_array);
	printf("errno=%d\n", errno);
	if (errno == ENOENT)
	{
		if (cmd_path)
		{
			free(cmd_path);
			ft_exit_msh(127, "command not found", data);
		}
		else
			ft_exit_msh(127, "No such file or directory", data);
	}
	// if (errno == ENOENT)
	// 	ft_exit_msh(127, "command not found", data);
	// if (errno == ENOENT)
	// 	ft_exit_msh(127, "No such file or directory", data);
	free(cmd_path);
	if (errno == EACCES)
		ft_exit_msh(126, "permission denied", data);
	else if (errno == EISDIR)
		ft_exit_msh(126, "is a directory", data);
	else
		ft_exit_msh(1, "execve failed", data);
}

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
	else
		return (WEXITSTATUS(status));
}
