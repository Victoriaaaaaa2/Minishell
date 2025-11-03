/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:17:25 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/03 17:30:02 by bkaras-g         ###   ########.fr       */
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
		if (((t_part *)((*part_begin)->cont))->str)
			free(((t_part *)((*part_begin)->cont))->str);
		free((*part_begin)->cont);
		free(*part_begin);
		*part_begin = next;
	}
	*part_begin = NULL;
}

void	ft_free_token(void *cont)
{
	if (!cont)
		return ;
	if (((t_tkn *)(cont))->name)
		free(((t_tkn *)(cont))->name);
	free(cont);
}

void	ft_free_env(void *cont)
{
	if (!cont)
		return ;
	if (((t_env *)cont)->key)
		free(((t_env *)cont)->key);
	if (((t_env *)cont)->value)
		free(((t_env *)cont)->value);
	free(cont);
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

void	ft_free_redir(t_redir *r)
{
	if (r->hdoc_fd != -1)
		close(r->hdoc_fd);
	if (r->target)
		free(r->target);
	free(r);
}

void	free_cmd(t_cmd *cmd)
{
	t_list	*next;

	if (!cmd)
		return ;
	if (cmd->argv)
		free_split(cmd->argv);
	while (cmd->redirs_in)
	{
		next = ((cmd->redirs_in))->next;
		ft_free_redir((t_redir *)(cmd->redirs_in->cont));
		free(cmd->redirs_in);
		cmd->redirs_in = next;
	}
	while (cmd->redirs_out)
	{
		next = cmd->redirs_out->next;
		ft_free_redir((t_redir *)(cmd->redirs_out->cont));
		free(cmd->redirs_out);
		cmd->redirs_out = next;
	}
	if (cmd->path)
		free(cmd->path);
}

void	ft_free_ast(t_ast **node)
{
	t_ast	*n;

	if (!node || !*node)
		return ;
	n = *node;
	if (n->type == NODE_COMMAND)
		free_cmd(&n->u_ast.cmd);
	else
	{
		ft_free_ast(&n->u_ast.s_op.left);
		ft_free_ast(&n->u_ast.s_op.right);
	}
	free(n);
	*node = NULL;
}

void	error_exit(int exit_code, char *msg, t_data *data)
{
	ft_clean_up(data);
	if (msg && msg[0])
	{
		write(2, msg, ft_strlen(msg));
		write(2, "\n", 1);
	}
	rl_clear_history();
	exit(exit_code);
}

void	ft_light_clean_up(t_data *data)
{
	// if (data->part_begin)
	// 	ft_lstclear_part(&data->part_begin);
	if (data->token_begin)
		ft_lstclear(&data->token_begin, ft_free_token);
	if (data->ast)
		ft_free_ast(&data->ast);
	if (data->pfd_list)
		ft_lstclear(&data->pfd_list, free);
	if (data->line) {
		free(data->line);
		data->line = NULL;
	}
}

void	ft_clean_up(t_data *data)
{
	ft_light_clean_up(data);
	if (data->envp_list)
		ft_lstclear(&data->envp_list, ft_free_env);
}

void	ft_close_fds(int fd_in, int fd_out)
{
	if (fd_in != -1)
		close(fd_in);
	if (fd_out != -1)
		close(fd_out);
}

void	ft_close_all_pipes_fds(t_data *data, t_ast *cmd)
{
	t_list	*pfd_cur;

	pfd_cur = data->pfd_list;
	// fprintf(stderr, "ast ptr: %p\n", cmd);
	// if (cmd)
	// 	printf("t_ast type: %s\n", ast_type_to_str(cmd->type));
	(void)cmd;
	while (pfd_cur)
	{
		// fprintf(stderr, "pfd[0]: %d, ",
		// ((int *)(pfd_cur->cont))[0]);
		// fprintf(stderr, "pfd[1]: %d\n",
		// ((int *)(pfd_cur->cont))[1]);
		// fflush(stderr);
		// if (!cmd || (cmd->u_ast.cmd.infile != ((int *)(pfd_cur->cont))[0]))
		// {
			if (close(((int *)(pfd_cur->cont))[0]) == -1)
			{
				// fprintf(stderr, "pid=%d", getpid());
				error_exit(EXIT_FAILURE, "ft_close_all_pipes_fds: pfd[0] close fail", data);
			}
		// }
		// if (!cmd || cmd->u_ast.cmd.outfile != ((int *)(pfd_cur->cont))[1])
		// {
			if (close(((int *)(pfd_cur->cont))[1]) == -1)
				error_exit(EXIT_FAILURE, "ft_close_all_pipes_fds: pfd[1] close fail", data);
		// }
		pfd_cur = pfd_cur->next;
	}
	// printf("\n");
}
