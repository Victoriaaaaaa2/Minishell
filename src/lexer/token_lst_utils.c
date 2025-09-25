/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_lst_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 12:46:54 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/25 18:31:03 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_lstadd_back_token(t_token **lst, t_token *new)
{
	t_token	*current;

	current = *lst;
	if (!current)
		*lst = new;
	else
	{
		while (current->next)
			current = current->next;
		current->next = new;
	}
}

t_token	*ft_lstnew_token(t_data *data)
{
	t_token	*p;

	p = (t_token *)malloc(sizeof(t_token));
	if (!p)
		return (NULL);
	p->name = ft_substr(data->line, data->start_index, 2);
	// printf("data->start_index: %d\n", data->start_index);
	// printf("data->line[data->start_index]: %c\n",
		// data->line[data->start_index]);
	if (data->line[data->start_index] == '&')
		p->type = AND;
	if (data->line[data->start_index] == '|')
		p->type = OR;
	if (data->line[data->start_index] == '<')
		p->type = HEREDOC;
	if (data->line[data->start_index] == '>')
		p->type = REDIR_APPEND;
	p->part_begin = NULL;
	p->next = NULL;
	return (p);
}

t_token	*ft_new_metachar_token(t_data *data)
{
	t_token	*token;

	token = (t_token *)malloc(sizeof(t_token));
	if (!token)
		error_exit("token malloc\n", data); // fonction cleanup a coder
	token->name = ft_substr(data->line, data->start_index, 1);
	if (!token->name)
		error_exit("token->name malloc\n", data); // fonction cleanup a coder
	if (data->line[data->start_index] == '|')
		token->type = PIPE;
	else if (data->line[data->start_index] == '<')
		token->type = REDIR_IN;
	else if (data->line[data->start_index] == '>')
		token->type = REDIR_OUT;
	else if (data->line[data->start_index] == '(')
		token->type = PAREN_OPEN;
	else if (data->line[data->start_index] == ')')
		token->type = PAREN_CLOSE;
	else if (data->line[data->start_index] == '&')
		token->type = SINGLE_AND;
	token->part_begin = NULL;
	token->next = NULL;
	return (token);
}

t_token	*ft_new_word_token(t_data *data)
{
	t_list	*current;
	char	*string;
	char	*tmp;
	t_token	*token;

	current = data->part_begin;
	tmp = NULL;
	string = malloc(sizeof(char));
	if (!string)
		error_exit("ft_new_word_token: string malloc error\n", data);
	string[0] = '\0';
	while (current)
	{
		tmp = ft_strjoin(string, ((t_part *)(current->content))->str);
		if (!tmp)
			error_exit("strjoin error\n", data);
		free(string);
		// free(((t_part *)(current->content))->str);
		string = tmp;
		// printf("string new word token: %s\n", string);
		current = current->next;
	}
	// besoin de gerer le cas
	token = (t_token *)malloc(sizeof(t_token));
	if (!token)
		error_exit("token malloc\n", data); // fonction cleanup a coder
	token->name = string;
	token->part_begin = data->part_begin;
	data->part_begin = NULL;
	token->type = WORD;
	token->next = NULL;
	return (token);
}
