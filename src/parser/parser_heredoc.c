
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
