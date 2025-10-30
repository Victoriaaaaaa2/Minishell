/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 14:20:56 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/26 18:43:54 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_write_tmp_hdoc(char *delim, t_data *data)
{
	char	*line;
	int		pipefd[2];

	if (pipe(pipefd) == -1)
		error_exit(EXIT_FAILURE, "pipe failed", data);
	while (1)
	{
		line = readline("> ");
		if (g_sig_flag == 128 + SIGINT)
			return (data->status = 128 + SIGINT,
				ft_close_fds(pipefd[0], pipefd[1]), free(line), -1);
		if (!line)
		{
			write(2, "warning: heredoc delimited by end-of-file\n", 42);
			return (close(pipefd[1]), pipefd[0]);
		}
		if (!ft_strncmp(line, delim, ft_strlen(delim))
			&& (line[ft_strlen(delim)] == '\n'
				|| line[ft_strlen(delim)] == '\0'))
			return (free(line), close(pipefd[1]), pipefd[0]);
		ft_putstr_fd(line, pipefd[1]);
		ft_putstr_fd("\n", pipefd[1]);
		free(line);
	}
}

// int	ft_write_tmp_hdoc(char *delim, t_data *data, t_ast *cmd_to_free)
// {
// 	char	*line;
// 	int		temp_fd;
// 	pid_t	pid;
// 	int		status;

// 	// ft_setsig_parent();
// 	// pid = fork();
// 	// if (pid == -1)
// 	// 	error_exit(EXIT_FAILURE, "ft_write_tmp_hdoc: fork failed", data);
// 	// if (pid == 0)
// 	// {
// 		// ft_setsig_main_process();
// 		// ft_free_ast(cmd_to_free);
// 		temp_fd = open(".heredoc.temp", O_CREAT | O_WRONLY | O_TRUNC, 0644);
// 		if (temp_fd == -1)
// 			error_exit(EXIT_FAILURE, "file open failed", data);
// 		while (1)
// 		{
// 			// write(1, "> ", 2);
// 			// line = get_next_line(STDIN_FILENO);
// 			line = readline("> ");
// 			// if !line && !g_sig_flag
// 			// 		error message()
// 			// if g_sig_flag
// 			// 		free and exit
// 			// if !line && !g_sig_flag
// 			//		break
// 			if (g_sig_flag == 128 + SIGINT)
// 			{
// 				close(temp_fd); //modify when hdoc is gonna be saved in pipe
// 				free(line);
// 				ft_clean_up(data);
// 				exit(128 + SIGINT);
// 			}
// 			if (!line)
// 			{
// 				write(2, "warning: heredoc delimited by end-of-file\n", 42);
// 				break ;	
// 			}
// 			if (!ft_strncmp(line, delim, ft_strlen(delim))
// 				&& (line[ft_strlen(delim)] == '\n'
// 					|| line[ft_strlen(delim)] == '\0'))
// 			{
// 				free(line);
// 				break ;
// 			}
// 			ft_putstr_fd(line, temp_fd);
// 			free(line);
// 		}
// 		close(temp_fd);
// 		ft_clean_up(data);
// 		exit(0);
// 	// }
// 	// else
// 	// {
// 	// 	wait(&status);
// 	// 	data->status = convert_exit_status(status, data);
// 	// 	ft_setsig_main_process();
// 	// 	if (data->status == 128 + SIGINT)
// 	// 		return (write(2, "\n", 1), 0);
// 	// 	return (1);
// 	// }
// }

// void	cmd_not_found(char *argv)
// {
// 	write(2, argv, ft_strlen(argv));
// 	write(2, ": command not found\n", 20);
// }

// void	check_cmd(char *argv, char **envp)
// {
// 	char	**cmd_args;
// 	char	*cmd_path;

// 	if (!argv || !argv[0])
// 		cmd_not_found(argv);
// 	else
// 	{
// 		cmd_args = ft_split(argv, ' ');
// 		if (!cmd_args || !cmd_args[0])
// 			cmd_not_found(argv);
// 		else
// 		{
// 			cmd_path = ft_get_cmd_path(cmd_args[0], envp);
// 			if (!cmd_path)
// 				cmd_not_found(argv);
// 			else
// 				free(cmd_path);
// 		}
// 		free_split(cmd_args);
// 	}
// }
