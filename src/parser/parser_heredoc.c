/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 12:26:51 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/24 15:30:08 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*delim_get_quote(char c, char *delim, t_data *data)
{
	int		start;
	char	*res;

	(data->cur)++;
	start = data->cur;
	res = NULL;
	while (delim[data->cur] && delim[data->cur] != c)
			(data->cur)++;
	if (start == data->cur)
		res = ft_strdup("");
	else
		res = ft_strjoin_expand(res, ft_substr(delim, start, data->cur - start), data);
	(data->cur)++;
	return (res);
}

char	*delim_get_basic(char *delim, t_data *data)
{
	int		start;
	char	*res;

	start = data->cur;
	res = NULL;
	while (delim[data->cur] && is_quote(delim[data->cur]) == false)
			(data->cur)++;
	res = ft_strjoin_expand(res, ft_substr(delim, start, data->cur - start), data); //saving chars after the '$[valid or invalid name]'
	return (res);
}

char	*find_delim(char *delim, t_data *data)
{
	char				*res;
	char				*tmp;

	data->cur = 0;
	res = NULL;
	while (delim[data->cur])
	{
		if (delim[data->cur] == '\'')
			res = ft_strjoin_expand(res, delim_get_quote('\'', delim, data), data);
		else if (delim[data->cur] == '\"')
			res = ft_strjoin_expand(res, delim_get_quote('\"', delim, data), data);
		else
		{
			tmp = delim_get_basic(delim, data);
			if (tmp == NULL)
				return (tmp);
			res = ft_strjoin_expand(res, tmp, data);
		}
	}
	if (!res)
		ft_exit_msh(EXIT_FAILURE, "find_delim: res malloc error", data);
	return (res);
}

void	pipe_and_check(int *pipefd, char *real_delim, t_data *data)
{
	if (pipe(pipefd) == -1)
	{
		free(real_delim);
		ft_exit_msh(EXIT_FAILURE, "pipe failed", data);
	}
}

int	ft_write_hdoc(char *delim, t_data *data)
{
	char	*line;
	int		pipefd[2];
	char	*real_delim;

	real_delim = find_delim(delim, data);
	pipe_and_check(pipefd, real_delim, data);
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
