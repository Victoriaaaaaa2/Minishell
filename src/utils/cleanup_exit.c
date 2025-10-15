/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:17:25 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/15 11:30:20 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_lstclear_part(t_list **part_begin)
{
	t_list	*next;

	if (!(*part_begin))
		return ;
	while (*part_begin)
	{
		next = (*part_begin)->next;
		if (((t_part *)((*part_begin)->content))->str)
			free(((t_part *)((*part_begin)->content))->str);
		free((*part_begin)->content);
		free(*part_begin);
		*part_begin = next;
	}
	*part_begin = NULL;
}

void ft_lstclear_token(t_token **token_list)
{
	t_token	*next;

	if (!(*token_list))
		return ;
	while (*token_list)
	{
		next = (*token_list)->next;
		if ((*token_list)->name)
			free((*token_list)->name);
		if ((*token_list)->part_begin)
			ft_lstclear_part(&((*token_list)->part_begin));
		free(*token_list);
		*token_list = next;
	}
	*token_list = NULL;
}

void ft_free_env(void *content)
{
	if (!content)
		return ;
	if (((t_env *)(content))->key)
		free(((t_env *)(content))->key);
	if (((t_env *)(content))->value)
		free(((t_env *)(content))->value);
	free(content);
}

void	free_split(char **cmd_args)
{
	int	i;

	i = 0;
	if (!cmd_args)
		return ;
	while (cmd_args && cmd_args[i])
	{
		free(cmd_args[i]);
		i++;
	}
	free(cmd_args);
}

void free_cmd(t_cmd *cmd)
{
	int		i;
	t_list	*next;

	i = 0;
    if (!cmd)
		return;
    if (cmd->argv)
		free_split(cmd->argv);
	while (cmd->redirs_in)
	{
		next = ((cmd->redirs_in))->next;
		if (((t_redir *)(cmd->redirs_in->content))->target)
			free(((t_redir *)(cmd->redirs_in->content))->target);
		free(((t_redir *)(cmd->redirs_in->content)));
		free(cmd->redirs_in);
		cmd->redirs_in = next;
	}
	while (cmd->redirs_out)
	{
		next = cmd->redirs_out->next;
		free(((t_redir *)(cmd->redirs_out->content))->target);
		free(((t_redir *)(cmd->redirs_in->content)));
		free(cmd->redirs_out);
		cmd->redirs_out = next;
	}
	if (cmd->path)
		free(cmd->path);
}

void ft_free_ast(t_ast *node)
{
    if (!node)
		return;
    if (node->type == NODE_COMMAND)
        free_cmd(&node->u_ast.cmd);
	else
	{
		ft_free_ast(node->u_ast.s_op.left);
		ft_free_ast(node->u_ast.s_op.right);
    }
    free(node);
}

void	error_exit(char *msg, t_data *data)
{
	if (data->part_begin)
		ft_lstclear_part(&data->part_begin);
	if (data->token_begin)
		ft_lstclear_token(&data->token_begin);
	if (data->ast)
		ft_free_ast(data->ast);
	if (data->envp_list)
		ft_lstclear(&data->envp_list, ft_free_env);
	free(data->line);
	// write(2, msg, ft_strlen(msg));
	ft_putendl_fd(msg, 2);
	rl_clear_history();
	exit(EXIT_FAILURE);//get the correct exit code here
	//for example for a multipipe --> exit code of the last cmd of the input line
}

void	ft_clean_up(t_data *data)
{
	// printf("ft_clean_up\n");
	if (data->part_begin)
		ft_lstclear_part(&data->part_begin);
	if (data->token_begin)
		ft_lstclear_token(&data->token_begin);
	if (data->ast)
		ft_free_ast(data->ast);
	// ft_print_envp_list(data->envp_list);
	if (data->envp_list)
	{
		printf("envp cleaning if\n");
		ft_lstclear(&data->envp_list, ft_free_env);
	}
	free(data->line);
}
