/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:17:25 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/26 18:48:01 by zhwu             ###   ########.fr       */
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

void	ft_free_token(void *content)
{
	if (!content)
		return ;
	if (((t_token *)(content))->name)
		free(((t_token *)(content))->name);
	free(content);
}

void	ft_free_env(void *content)
{
	if (!content)
		return ;
	if (((t_env *)content)->key)
		free(((t_env *)content)->key);
	if (((t_env *)content)->value)
		free(((t_env *)content)->value);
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

void	free_cmd(t_cmd *cmd)
{
	// int		i;
	t_list	*next;

	// i = 0;
	if (!cmd)
		return ;
	if (cmd->argv)
		free_split(cmd->argv);
	while (cmd->redirs_in)
	{
		next = ((cmd->redirs_in))->next;
		if (((t_redir *)(cmd->redirs_in->content))->heredoc_fd != -1)
			close(((t_redir *)(cmd->redirs_in->content))->heredoc_fd);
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
		free(((t_redir *)(cmd->redirs_out->content)));
		free(cmd->redirs_out);
		cmd->redirs_out = next;
	}
	if (cmd->path)
		free(cmd->path);
}

void	ft_free_ast(t_ast *node)
{
	if (!node)
		return ;
	if (node->type == NODE_COMMAND)
		free_cmd(&node->u_ast.cmd);
	else
	{
		ft_free_ast(node->u_ast.s_op.left);
		ft_free_ast(node->u_ast.s_op.right);
	}
	free(node);
	node = NULL;
}

void	error_exit(char *msg, t_data *data)
{
	ft_clean_up(data);
	// write(2, msg, ft_strlen(msg));
	ft_putendl_fd(msg, 2);
	rl_clear_history();
	exit(EXIT_FAILURE); // get the correct exit code here
						// for example for a multipipe --> exit code of the last cmd of the input line
}

void	ft_light_clean_up(t_data *data)
{
	if (data->part_begin)
		ft_lstclear_part(&data->part_begin);
	if (data->token_begin)
		ft_lstclear(&data->token_begin, ft_free_token);
	if (data->ast)
		ft_free_ast(data->ast);
	if (data->pfd_list)
		ft_lstclear(&data->pfd_list, free);
	if (data->line) {
		free(data->line);
		data->line = NULL;
	}
	data->cur = 0;
	data->ast = NULL;
}

void	ft_clean_up(t_data *data)
{
	if (data->part_begin)
		ft_lstclear_part(&data->part_begin);
	if (data->token_begin)
		ft_lstclear(&data->token_begin, ft_free_token);
	if (data->ast)
		ft_free_ast(data->ast);
	if (data->envp_list)
		ft_lstclear(&data->envp_list, ft_free_env);
	if (data->pfd_list)
		ft_lstclear(&data->pfd_list, free);
	if (data->line) {
		free(data->line);
		data->line = NULL;
	}
}

void	ft_close_fds(int fd_in, int fd_out)
{
	if (fd_in != -1)
		close(fd_in);
	if (fd_out != -1)
		close(fd_out);
}

void	ft_close_all_fds(t_data *data, t_ast *cmd)
{
	t_list	*pfd_cur;

	pfd_cur = data->pfd_list;
	// fprintf(stderr, "ast ptr: %p\n", cmd);
	// if (cmd)
	// 	printf("t_ast type: %s\n", ast_type_to_str(cmd->type));
	if (cmd && cmd->type == NODE_COMMAND)
	{
		// fprintf(stderr, "cmd: %s\n", cmd->u_ast.cmd.argv[0]);
		// fprintf(stderr, "cmd.infile: %d\n", cmd->u_ast.cmd.infile);
		// fprintf(stderr, "cmd.outfile: %d\n", cmd->u_ast.cmd.outfile);
		// fflush(stderr);
		if (cmd->u_ast.cmd.infile >= 0 && close(cmd->u_ast.cmd.infile) == -1)
			error_exit("ft_close_all_fds: infile close fail", data);
		if (cmd->u_ast.cmd.outfile >= 0 && close(cmd->u_ast.cmd.outfile) == -1)
			error_exit("ft_close_all_fds: outfile close fail", data);
	}
	while (pfd_cur)
	{
		// fprintf(stderr, "pfd[0]: %d, ",
		// ((t_pfd *)(pfd_cur->content))->pfd[0]);
		// fprintf(stderr, "pfd[1]: %d\n",
		// ((t_pfd *)(pfd_cur->content))->pfd[1]);
		// fflush(stderr);
		if (!cmd || (cmd->u_ast.cmd.infile != ((t_pfd *)(pfd_cur->content))->pfd[0]))
		{
			if (close(((t_pfd *)(pfd_cur->content))->pfd[0]) == -1)
				error_exit("ft_close_all_fds: pfd[0] close fail", data);
		}
		if (!cmd || cmd->u_ast.cmd.outfile != ((t_pfd *)(pfd_cur->content))->pfd[1])
		{
			if (close(((t_pfd *)(pfd_cur->content))->pfd[1]) == -1)
				error_exit("ft_close_all_fds: pfd[1] close fail", data);
		}
		pfd_cur = pfd_cur->next;
	}
	// printf("\n");
}
