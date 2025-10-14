/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 16:47:22 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/14 14:50:42 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// check also if pipe/and/or after PAREN_OPEN and before PAREN_CLOSE
void	ft_check_syntax(t_data *data, t_token *token)
{
	size_t	i;

	t_list *heredocs; // caster le content en char*
	heredocs = NULL;
	i = 0;
	if (!token)
		return ;
	while (token)
	{
		if (ft_is_pipe_and_or(token))
		{
			if (token->next == NULL)
				return(ft_handle_syntax_error(data, heredocs, token));
			token = token->next;
			if (ft_is_pipe_and_or(token) || ft_is_a_redir(token))
				return(ft_handle_syntax_error(data, heredocs, token));
		}
		if (ft_is_a_redir(token))
		{
			if (token->next == NULL)
				return(ft_handle_syntax_error(data, heredocs, token));
			if (token->type == HEREDOC
				&& token->next->type == WORD)
			{
				token = token->next;
				ft_save_heredoc(data, token->name, &heredocs);
				continue ;
			}
			token = token->next;
			if (token->type != WORD)
				return(ft_handle_syntax_error(data, heredocs, token));
		}
		if (token->type == WORD && token->next
			&& token->next->type == PAREN_OPEN)
			return(ft_handle_syntax_error(data, heredocs, token->next));
		token = token->next;
	}
}
