/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 16:47:22 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/10 18:15:39 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

//move to ft_handle_heredocs_and_exit() to reduce nb lines of ft_check_syntax()
void	ft_print_syntax_error(char	*token_name)
{
	write(2, "minishell: syntax error near unexpected token", 45);
	write(2, token_name, ft_strlen(token_name));
	write(2, "\n", 1);
}

int		ft_is_pipe_and_or(t_token *token)
{
	if (token->type == PIPE || token->type == AND || token->type == OR)
		return (1);
	else
		return (0);
}

void	ft_save_heredoc(size_t idx, size_t **tab)
{
	size_t	*new_tab;


}

void	ft_check_syntax(t_list *token)
{
	size_t	*heredoc_mask;
	size_t	i;

	heredoc_mask = calloc(ft_lstsize(token), sizeof(int));
	if (!heredoc_mask)
		error_exit("ft_check_syntax: malloc error");
	i = 0;
	if (!token)
		return ;
	while (token)
	{
		if (ft_is_pipe_and_or(token))
		{
			if (token->next == NULL)
				ft_handle_heredocs_and_exit();
			token = token->next;
			if (ft_is_pipe_and_or(token) || ft_is_a_redir(token))
			{
				ft_print_syntax_error(((t_token *)(token->content))->name);
				ft_handle_heredocs_and_exit();
			}
		}
		if (ft_is_a_redir(token))
		{
			if (token->next == NULL)
				ft_handle_heredocs_and_exit();
			if (((t_token *)(token->content))->type == HEREDOC && token->next->type == WORD)
			{
				ft_save_heredoc();
				token = token->next;
				continue;
			}
			token = token->next;
			if (token->type != WORD)
			{
				ft_print_syntax_error(token->name);
				ft_handle_heredocs_and_exit();
			}
		}
		token = token->next;
	}
}
