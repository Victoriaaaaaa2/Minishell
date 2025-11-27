/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_pipe.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 16:53:31 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/26 16:54:26 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_pipe(int *pipefd, t_data *data)
{
	if (pipe(pipefd) == -1)
		ft_exit_msh(EXIT_FAILURE, "pipe failed", data);
}

pid_t	ft_fork_and_check(t_data *data)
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
