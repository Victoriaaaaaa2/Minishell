/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 14:20:56 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/17 14:21:43 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	write_temp(char **argv)
{
	char	*line;
	int		temp_fd;

	temp_fd = open(".heredoc.temp", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (temp_fd == -1)
		error_exit("file open failed\n");
	while (1)
	{
		write(1, "> ", 2);
		line = get_next_line(STDIN_FILENO);
		if (!line)
			break ;
		if (!ft_strncmp(line, argv[2], ft_strlen(argv[2]))
			&& (line[ft_strlen(argv[2])] == '\n'
				|| line[ft_strlen(argv[2])] == '\0'))
		{
			free(line);
			break ;
		}
		ft_putstr_fd(line, temp_fd);
		free(line);
	}
	close(temp_fd);
	return (open(".heredoc.temp", O_RDONLY));
}

void	close_fds(int fd_in, int fd_out)
{
	if (fd_in != -1)
		close(fd_in);
	if (fd_out != -1)
		close(fd_out);
}

void	execute(char *argv, char **envp)
{
	char	**cmd_args;
	char	*cmd_path;

	if (!argv || !argv[0])
		exit(127);
	cmd_args = ft_split(argv, ' ');
	if (!cmd_args)
		error_exit("split\n");
	if (!cmd_args[0])
	{
		free_split(cmd_args);
		exit(EXIT_FAILURE);
	}
	cmd_path = get_cmd_path(cmd_args[0], envp);
	if (!cmd_path)
	{
		free_split(cmd_args);
		exit(127);
	}
	execve(cmd_path, cmd_args, envp);
	free_split(cmd_args);
	free(cmd_path);
	error_exit("execve failed\n");
}

void	cmd_not_found(char *argv)
{
	write(2, argv, ft_strlen(argv));
	write(2, ": command not found\n", 20);
}

void	check_cmd(char *argv, char **envp)
{
	char	**cmd_args;
	char	*cmd_path;

	if (!argv || !argv[0])
		cmd_not_found(argv);
	else
	{
		cmd_args = ft_split(argv, ' ');
		if (!cmd_args || !cmd_args[0])
			cmd_not_found(argv);
		else
		{
			cmd_path = get_cmd_path(cmd_args[0], envp);
			if (!cmd_path)
				cmd_not_found(argv);
			else
				free(cmd_path);
		}
		free_split(cmd_args);
	}
}
