/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_lst_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 12:46:54 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/24 16:26:29 by zhwu             ###   ########.fr       */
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
	if (data->line[data->start_index] == '&')
		p->type = AND;
	if (data->line[data->start_index] == '|')
		p->type = OR;
	if (data->line[data->start_index] == '<')
		p->type = HEREDOC;
	if (data->line[data->start_index] == '>')
		p->type = REDIR_APPEND;
	p->next = NULL;
	return (p);
}

t_token	*ft_new_metachar_token(t_data *data)
{
	t_token	*token;
	
	token = (t_token *)malloc(sizeof(t_token));
	if (!token)
		error_exit("token malloc\n", data); //fonction cleanup a coder
	token->name = ft_substr(data->line, data->start_index, 1);
	if (!token->name)
		error_exit("token->name malloc\n", data); //fonction cleanup a coder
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
	string = ((t_part *)(current->content))->str;
	//printf("string new word token: %s\n", string);
	//fflush(stdout);
	current = current->next;
	while (current)
	{
		tmp = ft_strjoin(string, ((t_part *)(current->content))->str);
		if (!tmp)
			error_exit("strjoin error\n", data);
		free(string);
		string = tmp;
		//printf("string new word token: %s\n", string);
		current = current->next;
	}
	// besoin de gerer le cas 
	token = (t_token *)malloc(sizeof(t_token));
	if (!token)
		error_exit("token malloc\n", data); //fonction cleanup a coder
	token->name = string;
	token->type = WORD;
	token->next = NULL;
	return (token);
}

void ft_lstclear_token(t_token **token_list)
{
	t_token	*next;

	if (!*token_list)
		return ;
	while (*token_list)
	{
		next = (*token_list)->next;
		free((*token_list)->name);
		free(*token_list);
		*token_list = next;
	}
}
