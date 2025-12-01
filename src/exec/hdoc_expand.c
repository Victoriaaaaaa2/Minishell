/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hdoc_expand.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 14:20:56 by zhwu              #+#    #+#             */
/*   Updated: 2025/12/01 11:27:59 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*exp_qts_hdoc(char *str, char *to_expand, t_data *data, char quote)
{
	int	to_close;

	to_close = 1;
	if (quote == '\'')
	{
		str = ft_strjoin_expand(str, ft_strdup("\'"), data);
		str = ft_strjoin_expand(str, \
			expand_quotes(to_expand, data, quote, &to_close), data);
		if (to_close)
			str = ft_strjoin_expand(str, ft_strdup("\'"), data);
	}
	else if (quote == '\"')
	{
		str = ft_strjoin_expand(str, ft_strdup("\""), data);
		str = ft_strjoin_expand(str, \
			expand_quotes(to_expand, data, quote, &to_close), data);
		if (to_close)
			str = ft_strjoin_expand(str, ft_strdup("\""), data);
	}
	return (str);
}

char	*get_basic_string(char *to_expand, t_data *data)
{
	int		start;
	char	*res;
	char	*dollar;

	start = data->cur;
	res = NULL;
	while (to_expand[data->cur] && is_quote(to_expand[data->cur]) == false)
	{
		if (to_expand[data->cur] == '$')
		{
			if (start < data->cur)
				res = ft_strjoin_expand(res, \
					ft_substr(to_expand, start, data->cur - start), data);
			dollar = get_dollar_string(false, to_expand, data);
			if (!dollar)
				return (NULL);
			res = ft_strjoin_expand(res, dollar, data);
			start = data->cur;
		}
		else
			(data->cur)++;
	}
	res = ft_strjoin_expand(res, \
		ft_substr(to_expand, start, data->cur - start), data);
	return (res);
}

char	*expand_hdoc_fname(char *to_expand, t_data *data)
{
	char	*str;
	char	*tmp;

	data->cur = 0;
	str = NULL;
	while (data->cur != -1 && to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
			str = exp_qts_hdoc(str, to_expand, data, '\'');
		else if (to_expand[data->cur] == '\"')
			str = exp_qts_hdoc(str, to_expand, data, '\"');
		else
		{
			tmp = get_basic_string(to_expand, data);
			if (!tmp)
				return (tmp);
			str = ft_strjoin_expand(str, tmp, data);
		}
	}
	return (str);
}

void	ft_expand_heredocs(t_list *redir, t_data *data)
{
	char	*str;
	char	*tmp;
	int		pipefd[2];

	ft_pipe(pipefd, data);
	str = get_next_line(((t_redir *)redir->cont)->hdoc_fd);
	while (str)
	{
		tmp = expand_hdoc_fname(str, data);
		if (data->malloc_failed)
		{
			close(((t_redir *)redir->cont)->hdoc_fd);
			close(pipefd[1]);
			close(pipefd[0]);
		}
		ft_putstr_fd(tmp, pipefd[1]);
		free(tmp);
		free(str);
		str = get_next_line(((t_redir *)redir->cont)->hdoc_fd);
	}
	close(((t_redir *)redir->cont)->hdoc_fd);
	close(pipefd[1]);
	((t_redir *)redir->cont)->hdoc_fd = pipefd[0];
}
