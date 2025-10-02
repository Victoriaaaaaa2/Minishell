/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 19:37:30 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/02 16:24:43 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_ast	*group(t_data *data)
{
	t_ast	*inside;

	data->token = (data->token)->next;
	inside = parse_and_or(data);
	if (!inside)
	{
		printf("syntax error : empty ()\n");
		return (NULL);
	}
	if (!data->token || strcmp((data->token)->name, ")"))
	{
		fprintf(stderr, "syntax error: expected ')'\n");
		return (inside);
	}
	data->token = (data->token)->next;
	return (inside);
}

t_redir	*redirection_list(t_data *data, char *redir, t_redir *redir_list)
{
	t_redir_type	rtype;
	t_redir			*r;
	char			*fname;
	
	fname = (data->token)->name;
	data->token = (data->token)->next; //go to the next token
	rtype = R_NONE;
	if (!strcmp(redir, ">"))
	rtype = R_OUT;
	else if (!strcmp(redir, ">>"))
	rtype = R_APPEND;
	else if (!strcmp(redir, "<"))
	rtype = R_IN;
	else if (!strcmp(redir, "<<"))
	rtype = R_HEREDOC;
	r = new_redir_node(fname, rtype, data);
	add_redir(&redir_list, r);
	return (redir_list);
}

t_redir	*redirection(char **args, t_redir *redir_list, t_data *data)
{
	char	*redir;
	int		i;

	i = 0;
	while (data->token && !is_operator(data->token->name))
	{
		if (!strcmp(data->token->name, ">") || !strcmp(data->token->name, ">>")
		|| !strcmp(data->token->name, "<") || !strcmp(data->token->name, "<<"))
		{
			redir = data->token->name; //stock the redir sign
			data->token = (data->token)->next; //go to the filename
			if (!data->token)
			{ 
				fprintf(stderr, "syntax error near redir\n");
				break; 
			}
			redir_list = redirection_list(data, redir, redir_list);
			continue;
		}
		args[i++] = data->token->name;
		data->token = (data->token)->next;
	}
	return (redir_list);
}
	
t_ast	*cmd_node(int argc, char **args, t_redir *redir_list, t_data *data)
{
	t_ast	*cmd_node;
	t_cmd	*cmd;
	
	args[argc] = NULL;
	if (argc == 0 && !redir_list)
		return NULL;
	cmd_node = new_cmd_node(args, redir_list, data);
	cmd = &cmd_node->u_data.cmd;
	cmd->argv = args;
    cmd->redirs = redir_list;
    return (cmd_node);
}

t_ast	*cmd_node_ast(t_data *data)
{
    char	**args;
    int		argc;
    t_redir *redir_list;

	argc = count_argc(data);
	args = (char **)malloc(sizeof(char *) * (argc + 1));
	if (!args)
		return (NULL);
	redir_list = NULL;
	redir_list = redirection(args, redir_list, data);
	return (cmd_node(argc, args, redir_list, data));
}
