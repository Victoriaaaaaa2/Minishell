
#include "../../includes/minishell.h"

char	*hdoc_get_quote(char c, char *delim, int *i, t_data *data)
{
	int		start;
	char	*res;

	(*i)++;
	start = *i;
	res = NULL;
	while (delim[*i] && delim[*i] != c)
			(*i)++;
	if (start == *i)
		res = ft_strdup("");
	else
		res = ft_strjoin_expand(res, ft_substr(delim, start, *i - start), data);
	(*i)++;
	return (res);
}

char	*hdoc_get_basic(char *delim, int *i, t_data *data)
{
	int		start;
	char	*res;

	start = *i;
	res = NULL;
	while (delim[*i] && is_quotes(delim[*i]) == false)
			(*i)++;
	res = ft_strjoin_expand(res, ft_substr(delim, start, *i - start), data); //saving chars after the '$[valid or invalid name]'
	return (res);	
}


char	*find_delim(char *delim, t_data *data)
{
	int					i = 0;
	char				*res;
	char				*tmp;

	res = NULL;
	while (delim[i])
	{
		if (delim[i] == '\'')
		{
			res = ft_strjoin_expand(res, hdoc_get_quote('\'', delim, &i, data), data);
		}
		else if (delim[i] == '\"')
		{
			res = ft_strjoin_expand(res, hdoc_get_quote('\"', delim, &i, data), data);
		}
		else
		{
			tmp = hdoc_get_basic(delim, &i, data);
			if (tmp == NULL)
				return (tmp);
			res = ft_strjoin_expand(res, tmp, data);
		}
	}
	if (!res)
		error_exit(EXIT_FAILURE, "find_delim: res malloc error", data);
	return (res);
}

int	ft_write_hdoc(char *delim, t_data *data)
{
	char	*line;
	int		pipefd[2];
	char	*real_delim;

	real_delim = find_delim(delim, data);
	if (pipe(pipefd) == -1)
	{
		free(real_delim);
		error_exit(EXIT_FAILURE, "pipe failed", data);
	}
	while (1)
	{
		line = readline("> ");
		if (g_sig_flag == 128 + SIGINT)
			return (free(real_delim), data->status = 128 + SIGINT,
				ft_close_fds(pipefd[0], pipefd[1]), free(line), -1);
		if (!line)
		{
			write(2, "warning: heredoc delimited by end-of-file\n", 42);
			return (free(real_delim), close(pipefd[1]), pipefd[0]);
		}
		if (!ft_strncmp(line, real_delim, ft_strlen(real_delim))
			&& (line[ft_strlen(real_delim)] == '\n'
				|| line[ft_strlen(real_delim)] == '\0'))
			return (free(real_delim), free(line), close(pipefd[1]), pipefd[0]);
		ft_putstr_fd(line, pipefd[1]);
		ft_putstr_fd("\n", pipefd[1]);
		free(line);
	}
}
