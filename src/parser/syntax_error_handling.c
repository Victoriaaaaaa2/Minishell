/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error_handling.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:45:38 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/01 19:21:31 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// move to ft_handle_syntax_error() to reduce nb lines of ft_check_syntax()
void	ft_print_syntax_error(char *token_name)
{
	ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
	ft_putstr_fd(token_name, 2);
	ft_putendl_fd("'", 2);
}

void	ft_save_heredoc(t_data *data, char *str, t_list **heredocs)
{
	t_list	*new;

	new = malloc(sizeof(t_list));
	if (!new)
		error_exit(EXIT_FAILURE, "ft_save_heredoc: malloc error", data);
	new->content = ft_strdup(str);
	if (!new->content)
	{
		free(new);
		error_exit(EXIT_FAILURE, "ft_save_heredoc: malloc error", data);
	}
	new->next = NULL;
	ft_lstadd_back(heredocs, new);
}
/*
 * Syntax error case: This heredoc does not save anywhere the input,
 * since it won't be used afterwards.
 */
void	ft_get_heredoc(char *delim)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (!ft_strncmp(line, delim, ft_strlen(delim))
			&& (line[ft_strlen(delim)] == '\n'
				|| line[ft_strlen(delim)] == '\0'))
		{
			free(line);
			break ;
		}
		free(line);
	}
}

void	ft_handle_syntax_error(t_data *data, t_list *heredocs, t_list *err_token)
{
	t_list	*cur;

	cur = heredocs;
	(void)data;
	if (err_token->next && ((t_token *)(err_token->next->content))->type == PAREN_OPEN)
		ft_print_syntax_error(((t_token *)(err_token->next->content))->name);
	else if (err_token->next)
		ft_print_syntax_error(((t_token *)(err_token->content))->name);
	while (cur)
	{
		ft_get_heredoc((char *)(cur->content));
		cur = cur->next;
	}
	if (err_token->next == NULL)
		ft_putstr_fd("minishell: syntax error near unexpected token `newline'\n", 2);
	ft_lstclear(&heredocs, free);
	data->status = 2;
	// ft_clean_up(data);
}
