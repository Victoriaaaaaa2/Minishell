/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:15:24 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/30 15:44:29 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
//functions from the lexer to adapt to save strings post-expansion
//warning: do NOT remove single or double quotes that appeared with expansions
// int     ft_part_len(char *line, int cur, int status)
// {
//     int len;

//     len = 0;
//     if (status == 0)
//     {
//         while (line[cur + len] && line[cur + len] != '\'' && line[cur + len] != '"')
//             len++;
//     }
//     else if (status == 1)
//     {
//         while (line[cur + len] && line[cur + len] != '\'')
//             len++;
//     }
//     else if (status == 2)
//     {
//         while (line[cur + len] && line[cur + len] != '"')
//             len++;
//     }
//     if (status != 0 && !line[cur + len]) // other quote not found --> error
//         return (-1);
//     return (len);
// }

// void	   ft_create_part(t_data *data)
// {
// 	t_part	*part;
// 	t_list	*new;
//     int     part_len;

// 	part = (t_part *)malloc(sizeof(t_part));
// 	if (!part)
// 		error_exit("ft_create_part: t_part malloc error", data);
//     if (data->part_status != 0) //skip the opening quote
//         data->cur++;
//     part_len = ft_part_len(data->line, data->cur, data->part_status);
//     if (part_len == -1 && data->part_status == 1)
//         error_exit("single quote not closed", data);
//     if (part_len == -1 && data->part_status == 2)
//         error_exit("double quote not closed", data);
//     part->str = ft_substr(data->line, data->cur, part_len);
//     if (!part->str)
//         error_exit("ft_create_part: part->str malloc error", data);
//     part->status = data->part_status;
// 	new = ft_lstnew(part);
// 	if (!new)
// 		error_exit("ft_create_part: t_list for t_part malloc error", data);
// 	ft_lstadd_back(&data->part_begin, new);
//     data->cur += part_len; //updating the current index to the end of the part
//     if (data->part_status != 0) //skip the closing quote
//         data->cur++;
//     data->part_status = 0;
// }

// //to adapt to post-expansion. Need only to loop on the parts then
// //to create the word, which is an argv[i] here or a redirection target/name
// t_data	lexer(char *line)
// {
// 	t_data	data;

// 	init_data(&data, line);

//     while(data.line[data.cur])
//     {
//         jump_spaces(&data);

//         while (data.line[data.cur] && !is_meta_char(data.line[data.cur]))
//         {
//             data.building_word = 1;
//             if (data.line[data.cur] == '\'')
//                 data.status = 1;
//             else if (data.line[data.cur] == '"')
//                 data.status = 2;
//             ft_create_part(&data);
//         }
// 		if (data.building_word)
// 			create_word(&data);
// 		if (data.line[data.cur] && data.line[data.cur] != ' ')
// 			create_token_operator(&data);
//     }
//     return (data);
// }



// void	ft_replace_env(t_data *data)
// {
// 	t_list	*cur;

// 	cur = data->part_begin;
// 	while (cur)
// 	{
// 		if (((t_part *)(cur->content))->status != 1)
// 			ft_expansion(cur, data);
// 		cur = cur->next;
// 	}
// }


// char	*ft_partjoin(t_data *data)
// {
// 	char	*string;
// 	char	*tmp;
// 	t_list	*current;

// 	tmp = NULL;
// 	string = malloc(sizeof(char));
// 	if (!string)
// 		error_exit("ft_new_word_token: string malloc error", data);
// 	string[0] = '\0';
// 	current = data->part_begin;
// 	while (current)
// 	{
// 		tmp = ft_strjoin(string, ((t_part *)(current->content))->str);
// 		if (!tmp)
// 		{
// 			free(string);
// 			error_exit("strjoin error", data);
// 		}
// 		free(string);
// 		string = tmp;
// 		current = current->next;
// 	}
// 	return (string);
// }


/*************************************** */
char	*ft_strjoin_expand(char *s1, char *s2, t_data *data)
{
	char	*str;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (!s1)
		return ((char *)s2);
	str = (char *)malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!str)
	{
		free(s1);
		free(s2);
		error_exit(EXIT_FAILURE, "get_dollar: malloc failed", data);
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
char	*get_dollar(char *to_expand, int *i, t_data *data)
{
	int		start;
	char	*res;
	t_list	*cur;

	(*i)++;
	if (to_expand[*i] == '?') //exit code expansion
		return ((*i)++, ft_itoa(data->status));
	else if (to_expand[*i] >= '0' && to_expand[*i] <= '9') //char after $ is a num
	{
		(*i)++;
		if (!to_expand[*i])
			return (NULL);
		else
			return (ft_strdup(""));
	}
	else if (!is_char_to_expand(to_expand[*i], true)) //$ at the end or followed by an invalid char
		return (ft_strdup("$"));
	start = *i;
	while (is_char_to_expand(to_expand[*i], *i == start))
		(*i)++;
	res = ft_substr(to_expand, start, *i - start);
	if (!res)
		error_exit(EXIT_FAILURE, "get_dollar: malloc failed", data);
	cur = data->envp_list;
	while (cur)
	{
		if (!ft_strcmp(res, ((t_env *)cur->content)->key))	
			return (free(res), ft_strdup(((t_env *)cur->content)->value));
		cur = cur->next;
	}
	// return ((char *)1);
	if (to_expand[*i] == '\0' && start == 1)
		return (NULL);
	else
		return (ft_strdup(""));
}

char	*get_quote(char c, char *to_expand, int *i, t_data *data)
{
	int		start;
	char	*res;

	(*i)++;
	start = *i;
	res = NULL;
	while (to_expand[*i] && to_expand[*i] != c)
	{
		if (c == '"' && to_expand[*i] == '$')
		{
			if (start < *i)
				res = ft_strjoin_expand(res, ft_substr(to_expand, start, *i - start), data);
			res = ft_strjoin_expand(res, get_dollar(to_expand, i, data), data);			
			start = *i;
		}
		else
			(*i)++;
	}
	if (start == *i)
		res = ft_strdup("");
	else
		res = ft_strjoin_expand(res, ft_substr(to_expand, start, *i - start), data);
	(*i)++;
	return (res);
}

char	*get_basic(char *to_expand, int *i, t_data *data)
{
	int		start;
	char	*res;
	char	*dollar;

	// (*i)++;
	start = *i;
	res = NULL;
	while (to_expand[*i] && is_quotes(to_expand[*i]) == false)
	{
		if (to_expand[*i] == '$')
		{
			if (start < *i) //saving chars before the '$'
				res = ft_strjoin_expand(res, ft_substr(to_expand, start, *i - start), data);
			dollar = get_dollar(to_expand, i, data);
			if (!dollar)
				return (dollar);
			// if (dollar == (char *)1)
			// 	return ((char *)1);	// env variable not found && it was the only thing in to_expand (e.g. `$inexistant')
			// else if (dollar == NULL)
			// 	return (NULL);	// malloc failed
			res = ft_strjoin_expand(res, dollar, data);
			start = *i;
		}
		else
			(*i)++;
	}
	res = ft_strjoin_expand(res, ft_substr(to_expand, start, *i - start), data); //saving chars after the '$[valid or invalid name]'
	// (*i)++;
	return (res);	
}


// return values :
//		NULL:			an allocation failed
//		1:				to_expand was only containing one '$' followed by an env var to expand, 
//						and it was not found (e.g. `$inexistant')
//		anything else:	the function successfully expanded to_expand
char	*expand(char	*to_expand, t_data *data)
{
	char	*str;
	char	*tmp;
	int		i = 0;

	str = NULL;
	while (to_expand[i])
	{
		if (to_expand[i] == '\'')
		{
			str = ft_strjoin_expand(str, get_quote('\'', to_expand, &i, data), data);
		}
		else if (to_expand[i] == '\"')
		{
			str = ft_strjoin_expand(str, get_quote('\"', to_expand, &i, data), data);
		}
		else
		{
			tmp = get_basic(to_expand, &i, data);
			if (tmp == NULL)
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
		if (((t_redir *)cur->content)->redir_type != R_HEREDOC)
		{
			expanded = expand(((t_redir *)cur->content)->target, data);
			free(((t_redir *)cur->content)->target);
			((t_redir *)cur->content)->target = NULL;
			((t_redir *)cur->content)->target = expanded;
		}
		cur = cur->next;
	}
	cur = ast->u_ast.cmd.redirs_out;
	while (cur)
	{
		expanded = expand(((t_redir *)cur->content)->target, data);
		free(((t_redir *)cur->content)->target);
		((t_redir *)cur->content)->target = NULL;
		((t_redir *)cur->content)->target = expanded;
		cur = cur->next;
	}
}

