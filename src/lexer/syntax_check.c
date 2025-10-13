/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 16:47:22 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/13 15:02:20 by bkaras-g         ###   ########.fr       */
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

void	ft_save_heredoc(char *str, char ***res)
{
	size_t	*new_tab;


}
//check also if pipe/and/or after PAREN_OPEN and before PAREN_CLOSE
void	ft_check_syntax(t_list *token)
{
	size_t	i;
	t_list	*heredocs; //caster le content en char*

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
			if (((t_token *)(token->content))->type == HEREDOC && ((t_token *)(token->next->content))->type == WORD)
			{
				token = token->next;
				ft_save_heredoc(((t_token *)(token->content))->name);
				continue;
			}
			token = token->next;
			if (((t_token *)(token->content))->type != WORD)
			{
				ft_print_syntax_error(((t_token *)(token->content))->name);
				ft_handle_heredocs_and_exit();
			}
		}
		if (((t_token *)(token->content))->type == WORD && token->next && ((t_token *)(token->next->content))->type == PAREN_OPEN)
		{
			ft_print_syntax_error(((t_token *)(token->next->content))->name);
			ft_handle_heredocs_and_exit();
		}
		token = token->next;
	}
}
