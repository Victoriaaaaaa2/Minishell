/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 14:20:56 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/12 18:55:45 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	collect_input(char *delim, t_data *data)
{
	
}


void	write_temp(char *delim, t_data *data)
{
	char	*line;
	int		temp_fd;
	pid_t	pid;

	temp_fd = open(".heredoc.temp", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (temp_fd == -1)
		error_exit("file open failed\n", data);
	while (1)
	{
		// write(1, "> ", 2);
		// line = get_next_line(STDIN_FILENO);
		line = readline("> ");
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
// 			cmd_path = get_cmd_path(cmd_args[0], envp);
// 			if (!cmd_path)
// 				cmd_not_found(argv);
// 			else
// 				free(cmd_path);
// 		}
// 		free_split(cmd_args);
// 	}
// }
