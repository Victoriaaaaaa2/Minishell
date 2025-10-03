/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar_June.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 19:37:30 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/03 14:59:41 by bkaras-g         ###   ########.fr       */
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
	if (!data->token || ft_strncmp((data->token)->name, ")", 2))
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
	if (!ft_strncmp(redir, ">", 2))
	rtype = R_OUT;
	else if (!ft_strncmp(redir, ">>", 3))
	rtype = R_APPEND;
	else if (!ft_strncmp(redir, "<", 2))
	rtype = R_IN;
	else if (!ft_strncmp(redir, "<<", 3))
	rtype = R_HEREDOC;
	r = new_redir_node(fname, rtype, data);
	add_redir(&redir_list, r);
	return (redir_list);
}

static void	ft_get_cmd_data(t_ast *cmd, t_data *data)
{
	char	*redir;
	int		i;

	i = 0;
	while (data->token && !ft_is_token_control_operator(data->token->name))
	{
		if (ft_is_a_redir(data->token))
		{
			redir = data->token->name; //stock the redir sign
			data->token = (data->token)->next; //go to the filename
			if (!data->token)
			{
				ft_handle_syntax_error(data); //to print syntax error msg
				break;
			}
			redirection_list(data, redir, cmd);
			continue;
		}
		cmd->u_ast.cmd.argv[i++] = data->token->name;
		data->token = (data->token)->next;
	}
}

t_ast	*cmd_node_ast(t_data *data)
{
	t_ast	*cmd;

	cmd = ft_init_cmd_node(data);

	cmd->u_ast.cmd.argc = count_argc(data);
	cmd->u_ast.cmd.argv = (char **)malloc(sizeof(char *) * (cmd->u_ast.cmd.argc + 1));
	cmd->u_ast.cmd.argv[cmd->u_ast.cmd.argc] = NULL; //NULL terminating argv
	if (!cmd->u_ast.cmd.argv)
		return (NULL);
	ft_get_cmd_data(cmd, data);
	return (new_cmd_node(cmd, data));
}
