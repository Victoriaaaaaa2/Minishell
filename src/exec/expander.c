/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Victoria <Victoria@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:15:24 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/18 17:28:06 by Victoria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../includes/minishell.h"

char	*ft_strjoin_expand(char *s1, char *s2, t_data *data)
{
	char	*str;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (s2 == (char *)1)
		return (s1);
	if (!s2)
	{
		free(s1);
		ft_exit_msh(EXIT_FAILURE, "expander: malloc failed", data);
	}
	if (!s1)
		return (s2);
	str = (char *)malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!str)
	{
		free(s1);
		free(s2);
		ft_exit_msh(EXIT_FAILURE, "get_dollar: malloc failed", data);
	}
	while (s1[j])
		str[i++] = s1[j++];
	j = 0;
	while (s2[j])
	{
		str[i++] = s2[j++];
	}
	(free(s1), free(s2));
	return (str[i] = '\0', str);
}

bool	is_char_to_expand(char c, bool first_char)
{
	if (first_char)
		return (ft_isalpha(c) || c == '_');
	else
		return (ft_isalnum(c) || c == '_');
}

bool	is_quotes(char c)
{
	return (c == '\'' || c == '\"');
}

char	*direct_return(bool in_quotes, char *to_expand, t_data *data)
{
	char	*res;

	if (to_expand[data->cur] == '?') //exit code expansion
	{
		res = ft_itoa(data->status);
		if (!res)
			ft_exit_msh(EXIT_FAILURE, "direct_return: malloc failed", data);
		return ((data->cur)++, res);
	}
	else if (to_expand[data->cur] >= '0' && to_expand[data->cur] <= '9') //char after $ is a num
	{
		(data->cur)++;
		if (data->cur == 2 && !to_expand[data->cur])
			return ((char *)1);
		else
		{
			res = ft_strdup("");
			if (!res)
				ft_exit_msh(EXIT_FAILURE, "direct_return: malloc failed", data);
			return (res);
		}
	}
	else if (!in_quotes && is_quotes(to_expand[data->cur]))
	{
		res = ft_strdup("");
		if (!res)
			ft_exit_msh(EXIT_FAILURE, "direct_return: malloc failed", data);
		return (res);
			ft_exit_msh(EXIT_FAILURE, "direct_return: malloc failed", data);
		return (res);
	}
	else//$ at the end or followed by an invalid char
	{
		res = ft_strdup("$");
		if (!res)
			ft_exit_msh(EXIT_FAILURE, "direct_return: malloc failed", data);
		return (res);
	}
}

char	*replace_dollar(char *res, t_data *data)
{
	t_list	*cur;
	char	*found;

	cur = data->envp_list;
	if (!ft_strcmp(res, "OLDPWD") && !data->oldpwd_unset)
	{
		if (data->oldpwd)
		{
			found = ft_strdup(data->oldpwd);
			if (!found)
				ft_exit_msh(EXIT_FAILURE, "search_dollar: malloc failed", data);
			return (free(res), found);
		}
		else
			return (free(res), (char *)1);
	}
	while (cur)
	{
		if (!ft_strcmp(res, ((t_env *)cur->cont)->key))
		{
			if (((t_env *)cur->cont)->value == NULL)
				return (free(res), (char *)1);
			found = ft_strdup(((t_env *)cur->cont)->value);
			if (!found)
				ft_exit_msh(EXIT_FAILURE, "search_dollar: malloc failed", data);
			return (free(res), found);
		}
		cur = cur->next;
	}
	return (free(res), (char *)1);
}
/*
* gets the var name to expand after the $ (stored in res) and compares it to the keys
* of the envp_list.
*
* @return
- the exit code if "$?"

- ft_strdup("$") if spaces after the '$' or nothing after the '$'

- 1 if to_expand only contains one '$' followed by an env var to expand or not,
	and it was not found if expandable (e.g. `$inexistant')

- ft_strdup("") if '$' expansion fail like last one, but there are chars before and/or after

- if found, the expanded value corresponding of the environment variable
*
*/
char	*get_dollar(bool in_quotes, char *to_expand, t_data *data)
{
	int		start;
	char	*res;

	(data->cur)++;
	if (to_expand[data->cur] == '?'
		|| (to_expand[data->cur] >= '0' && to_expand[data->cur] <= '9')
		|| !is_char_to_expand(to_expand[data->cur], true)
		|| to_expand[data->cur] == '"' || to_expand[data->cur] == '\'')
		return (direct_return(in_quotes, to_expand, data));
	start = data->cur;
	while (is_char_to_expand(to_expand[data->cur], data->cur == start))
		(data->cur)++;
	res = ft_substr(to_expand, start, data->cur - start);
	if (!res)
		ft_exit_msh(EXIT_FAILURE, "get_dollar: malloc failed", data);
	res = replace_dollar(res, data);
	if (res)
		return (res);
	if (to_expand[data->cur] == '\0' && start == 1)
		return (NULL);
	else
	{
		res = ft_strdup("");
		if (!res)
			ft_exit_msh(EXIT_FAILURE, "get_dollar: malloc failed", data);
		return (res);
	}
}

char	*get_double_quote(char *to_expand, t_data *data)
{
	int		start;
	char	*res;

	(data->cur)++;
	start = data->cur;
	res = NULL;
	while (to_expand[data->cur] && to_expand[data->cur] != '"')
	{
		if (to_expand[data->cur] == '$')
		{
			res = ft_strjoin_expand(res, get_dollar(true, to_expand, data), data);
			start = data->cur;
		}
		else
		{
			while (to_expand[data->cur] != '"' && to_expand[data->cur] != '$')
				(data->cur)++;
			if (data->cur != start)
				res = ft_strjoin_expand(res, ft_substr(to_expand, start, data->cur - start), data);
		}
	}
	if (to_expand[data->cur])
		(data->cur)++;
	if (!res)
		res = ft_strdup("");
	if (!res)
		ft_exit_msh(EXIT_FAILURE, "get_double_quote: malloc failed", data);
	return (res);
}

char	*get_single_quote(char *to_expand, t_data *data)
{
	int		start;
	char	*res;

	(data->cur)++;
	start = data->cur;
	while (to_expand[data->cur] != '\'')
		(data->cur)++;
	res = ft_substr(to_expand, start, data->cur - start);
	if (!res)
		ft_exit_msh(EXIT_FAILURE, "get_single_quote: malloc failed", data);
	if (to_expand[data->cur])
		(data->cur)++;
	return (res);
}

char	*get_basic(char *to_expand, t_data *data)
{
	int		start;
	char	*res;
	char	*dollar;

	// (data->cur)++;
	start = data->cur;
	res = NULL;
	while (to_expand[data->cur] && is_quotes(to_expand[data->cur]) == false)
	{
		if (to_expand[data->cur] == '$')
		{
			if (start < data->cur) //saving chars before the '$'
				res = ft_strjoin_expand(res, ft_substr(to_expand, start, data->cur - start), data);
			dollar = get_dollar(false, to_expand, data);
			// if (dollar == (char *)1)
			// 	return ((char *)1);	// env variable not found && it was the only thing in to_expand (e.g. `$inexistant')
			// else if (dollar == NULL)
			// 	return (NULL);	// malloc failed
			res = ft_strjoin_expand(res, dollar, data);
			start = data->cur;
		}
		else
			(data->cur)++;
	}
	res = ft_strjoin_expand(res, ft_substr(to_expand, start, data->cur - start), data); //saving chars after the '$[valid or invalid name]'
	// (data->cur)++;
	return (res);
}


// return values :
//		NULL:			an allocation failed
//		1:				to_expand was only containing one '$' followed by an env var to expand,
//						and it was not found (e.g. `$inexistant')
//		anything else:	the function successfully expanded to_expand
char	*expand(char *to_expand, t_data *data, int is_heredoc)
{
	char	*str;
	char	*tmp;

	data->cur = 0;
	str = NULL;
	while (to_expand[data->cur])
	{
		if (to_expand[data->cur] == '\'')
		{
			if (is_heredoc)
			{
				if (!str)
					tmp = ft_strdup("\'");
				else
					tmp = ft_strjoin(str, "\'");
				if (!tmp)
					ft_exit_msh(EXIT_FAILURE, "expand: malloc failed", data);
				free(str);
				str = tmp;
				data->cur++;
			}
			else
				str = ft_strjoin_expand(str, get_single_quote(to_expand, data), data);
		}
		else if (to_expand[data->cur] == '\"')
		{
			if (is_heredoc)
			{
				if (!str)
					tmp = ft_strdup("\"");
				else
					tmp = ft_strjoin(str, "\"");
				if (!tmp)
					ft_exit_msh(EXIT_FAILURE, "expand: malloc failed", data);
				free(str);
				str = tmp;
				data->cur++;
			}
			else
				str = ft_strjoin_expand(str, get_double_quote(to_expand, data), data);
		}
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
		expanded = expand(cmd->argv[i], data, 0);
		free(cmd->argv[i]);
		cmd->argv[i] = NULL;
		if (expanded)
			cmd->argv[j++] = expanded;
		i++;
	}
	// return (1);
}

void	ft_expand_ast(t_ast *ast, t_data *data)
{
	t_list	*cur;
	char	*expanded;

	ft_expand_argv(&ast->u_ast.cmd, data);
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
			expanded = expand(((t_redir *)cur->cont)->target, data, 0);
			free(((t_redir *)cur->cont)->target);
			((t_redir *)cur->cont)->target = NULL;
			((t_redir *)cur->cont)->target = expanded;
		}
		cur = cur->next;
	}
	cur = ast->u_ast.cmd.redirs_out;
	while (cur)
	{
		expanded = expand(((t_redir *)cur->cont)->target, data, 0);
		free(((t_redir *)cur->cont)->target);
		((t_redir *)cur->cont)->target = NULL;
		((t_redir *)cur->cont)->target = expanded;
		cur = cur->next;
	}
}

