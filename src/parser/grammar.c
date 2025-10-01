/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 19:37:30 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/01 20:28:03 by zhwu             ###   ########.fr       */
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

t_redir	*redirection_list(t_data *data, char *op, t_redir *redir_list)
{
	t_redir_type	rtype;
	t_redir			*r;
	char			*fname;
	
	fname = (data->token)->name;
	data->token = (data->token)->next; //consume
	rtype = R_NONE;
	if (!strcmp(op, ">"))
	rtype = R_OUT;
	else if (!strcmp(op, ">>"))
	rtype = R_APPEND;
	else if (!strcmp(op, "<"))
	rtype = R_IN;
	else if (!strcmp(op, "<<"))
	rtype = R_HEREDOC;
	r = new_redir_node(fname, rtype, data);
	r->next = redir_list;
	redir_list = r;
	return (redir_list);
}

t_redir	*redirection(int *argc, char **args, t_redir *redir_list, t_data *data)
{
	char			*op;
	
	while (data->token &&
		strcmp((data->token)->name,"|") &&
		strcmp((data->token)->name,"&&") &&
		strcmp((data->token)->name,"||") &&
		strcmp((data->token)->name,")"))
	{
		if (!strcmp(data->token->name, ">") || !strcmp(data->token->name, ">>")
		|| !strcmp(data->token->name, "<") || !strcmp(data->token->name, "<<"))
		{
			op = data->token->name;
			data->token = (data->token)->next;
			if (!data->token)
			{ 
				fprintf(stderr, "syntax error near redir\n");
				break; 
			}
			redir_list = redirection_list(data, op, redir_list);
			continue;
		}
		args[(*argc)++] = data->token->name;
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
	cmd->argv = calloc(argc + 1, sizeof(char*));
    for (int i=0; i<argc; i++)
		cmd->argv[i] = strdup(args[i]);
    cmd->argv[argc] = NULL;
    cmd->redirs = redir_list;
    return (cmd_node);
}

t_ast	*cmd_node_ast(t_data *data)
{
    char	*args[64];
    int		argc;
    t_redir *redir_list;

	argc = 0;
	redir_list = NULL;
	redir_list = redirection(&argc, args, redir_list, data);
	return (cmd_node(argc, args, redir_list, data));
}
