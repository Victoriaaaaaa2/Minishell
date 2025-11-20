/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:15:24 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/20 19:12:17 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*expand_quotes_inner(char *res, char *to_expand, t_data *data, char quote)
{
	int		start;

	start = data->cur;
	while (to_expand[data->cur] && to_expand[data->cur] != quote)
	{
		if (to_expand[data->cur] == '$')
		{
			res = ft_strjoin_expand(res, get_dollar(true, to_expand, data), data);
			start = data->cur;
		}
		else
		{
			while (to_expand[data->cur] != quote && to_expand[data->cur] != '$')
				(data->cur)++;
			if (data->cur != start)
				res = ft_strjoin_expand(res,\
					ft_substr(to_expand, start, data->cur - start), data);
		}
	}
	return (res);
}

char	*expand_quotes(char *to_expand, t_data *data, char quote)
{
	char	*res;

	(data->cur)++;
	res = NULL;
	res = expand_quotes_inner(res, to_expand, data, quote);
	if (to_expand[data->cur])
		(data->cur)++;
	if (!res)
		res = ft_strdup_and_check("", "expand_quotes: malloc failed", data);
	return (res);
}

char	*get_single_quotes(char *to_expand, t_data *data)
{
	int		start;
	char	*res;

	(data->cur)++;
	start = data->cur;
	while (to_expand[data->cur] != '\'')
		(data->cur)++;
	res = ft_substr(to_expand, start, data->cur - start);
	if (!res)
		ft_exit_msh(EXIT_FAILURE, "get_single_quotes: malloc failed", data);
	if (to_expand[data->cur])
		(data->cur)++;
	return (res);
}

char	*get_basic(char *to_expand, t_data *data)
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
			if (start < data->cur) //saving chars before the '$'
				res = ft_strjoin_expand(res, ft_substr(to_expand, start, data->cur - start), data);
			dollar = get_dollar(false, to_expand, data);
			res = ft_strjoin_expand(res, dollar, data);
			start = data->cur;
		}
		else
			(data->cur)++;
	}
	res = ft_strjoin_expand(res, ft_substr(to_expand, start, data->cur - start), data); //saving chars after the '$[valid or invalid name]'
	return (res);
}

char	*expand_quotes_heredoc(char *str, char *to_expand, t_data *data, char quote)
{
	if (quote == '\'')
	{
		str = ft_strjoin_expand(str, ft_strdup("\'"), data);
		str = ft_strjoin_expand(str, expand_quotes(to_expand, data, quote), data);
		str = ft_strjoin_expand(str, ft_strdup("\'"), data);
	}
	else if (quote == '\"')
	{
		str = ft_strjoin_expand(str, ft_strdup("\""), data);
		str = ft_strjoin_expand(str, expand_quotes(to_expand, data, quote), data);
		str = ft_strjoin_expand(str, ft_strdup("\""), data);
	}
	return (str);	
}

char	*expand_heredoc(char *to_expand, t_data *data)
{
	char	*str;
	char	*tmp;

	data->cur = 0;
	str = NULL;
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
			str = expand_quotes_heredoc(str, to_expand, data, '\'');
		else if (to_expand[data->cur] == '\"')
			str = expand_quotes_heredoc(str, to_expand, data, '\"');
		else
		{
			tmp = get_basic(to_expand, data);
			if (!tmp)
				return (tmp);
			str = ft_strjoin_expand(str, tmp, data);
		}
	}
	return (str);
}


/*
return values :
		NULL:			an allocation failed
		1:				to_expand was only containing one '$' followed by an env var to expand,
						and it was not found (e.g. `$inexistant')
		anything else:	the function successfully expanded to_expand
*/
char	*expand(char *to_expand, t_data *data)
{
	char	*str;
	char	*tmp;

	data->cur = 0;
	str = NULL;
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
			str = ft_strjoin_expand(str, get_single_quotes(to_expand, data), data);
		else if (to_expand[data->cur] == '\"')
			str = ft_strjoin_expand(str, expand_quotes(to_expand, data, '"'), data);
		else
		{
			tmp = get_basic(to_expand, data);
			if (!tmp)
				return (tmp);
			str = ft_strjoin_expand(str, tmp, data);
		}
	}
	return (str);
}

// char	*expansion_test(char *str, t_data *data) {
// 	str = expand(str, data);
// 	if (str == NULL)
// 		return (0); // error
// 	else if (str == (char *)1)	// if str == 1 -> invalid argv[i] (e.g `$inexistant')
// 		return ft_strdup("[invalid]");
// 	else
// 		return (str);
// }

// int	ft_expansion(t_cmd *cmd, t_data *data)
// {
// 	char	*expanded;
// 	int	j;
// 	int	i;

// 	i = 0;
// 	j = 0;
// 	while (cmd->argv[i])
// 	{
// 		expanded = expand(cmd->argv[i], data);
// 		free(cmd->argv[i]);
// 		cmd->argv[i] = NULL;
// 		if (expanded == NULL)
// 			return (0); // error
// 		else if (expanded != (char *)1)	// if expanded == 1 -> invalid argv[i] (e.g `$inexistant')
// 			cmd->argv[j++] = expanded;
// 		++i;
// 	}
// 	return (1);
// }


void	ft_expand_argv(t_cmd *cmd, t_data *data)
{
	char	*expanded;
	int		j;
	int		i;

	i = 0;
	j = 0;
	while (cmd->argv[i])
	{
		expanded = expand(cmd->argv[i], data);
		free(cmd->argv[i]);
		cmd->argv[i] = NULL;
		if (expanded)
			cmd->argv[j++] = expanded;
		i++;
	}
}

void	ft_expand_redirs_in(t_ast *ast, t_data *data)
{
	t_list	*cur;
	char	*expanded;

	cur = ast->u_ast.cmd.redirs_in;
	while (cur)
	{
		if (((t_redir *)cur->cont)->redir_type == R_HEREDOC)
		{
			if (!ft_strchr(((t_redir *)(cur->cont))->target,  '\'')
				&& !ft_strchr(((t_redir *)(cur->cont))->target,  '"'))
				ft_expand_heredocs(ast, data);
		}
		else
		{
			expanded = expand(((t_redir *)cur->cont)->target, data);
			free(((t_redir *)cur->cont)->target);
			((t_redir *)cur->cont)->target = NULL;
			((t_redir *)cur->cont)->target = expanded;
		}
		cur = cur->next;
	}
}

void	ft_expand_ast(t_ast *ast, t_data *data)
{
	t_list	*cur;
	char	*expanded;

	ft_expand_argv(&ast->u_ast.cmd, data);
	ft_expand_redirs_in(ast, data);
	cur = ast->u_ast.cmd.redirs_out;
	while (cur)
	{
		expanded = expand(((t_redir *)cur->cont)->target, data);
		free(((t_redir *)cur->cont)->target);
		((t_redir *)cur->cont)->target = NULL;
		((t_redir *)cur->cont)->target = expanded;
		cur = cur->next;
	}
}
