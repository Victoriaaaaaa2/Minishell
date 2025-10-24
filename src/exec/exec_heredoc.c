/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 14:20:56 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/24 18:55:45 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_write_tmp_hdoc(char *delim, t_data *data)
{
	char	*line;
	int		temp_fd;
	pid_t	pid;
	int		status;

	ft_setsig_hdoc_parent();
	pid = fork();
	if (pid == -1)
		error_exit("ft_write_tmp_hdoc: fork failed", data);
	if (pid == 0)
	{
		ft_setsig_hdoc_child();
		temp_fd = open(".heredoc.temp", O_CREAT | O_WRONLY | O_TRUNC, 0644);
		if (temp_fd == -1)
			error_exit("file open failed", data);
		while (1)
		{
			// write(1, "> ", 2);
			// line = get_next_line(STDIN_FILENO);
			line = readline("> ");
			if (!line && !g_sig_flag)
				write(2, "warning: heredoc delimited by end-of-file\n", 42);
			if (g_sig_flag == SIGINT)
			{
				close(temp_fd); //modify when hdoc is gonna be saved in pipe
				free(line);
				ft_clean_up(data);
				exit(130);
			}
			if (!line)
				break ;
			if (!ft_strncmp(line, delim, ft_strlen(delim))
				&& (line[ft_strlen(delim)] == '\n'
					|| line[ft_strlen(delim)] == '\0'))
			{
				free(line);
				break ;
			}
			ft_putstr_fd(line, temp_fd);
			free(line);
		}
		close(temp_fd);
		ft_clean_up(data);
		exit(0);
	}
	else
	{
		wait(&status);
		ft_setsig_main_process();
	}
}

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
