/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 13:32:43 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/18 18:22:40 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

const char *token_type_to_str(t_token_type type)
{
    switch (type)
    {
        case WORD:        return "WORD";
        case PIPE:        return "PIPE";
        case REDIR_IN:    return "REDIR_IN";
        case REDIR_OUT:   return "REDIR_OUT";
        case PAREN_OPEN:  return "PAREN_OPEN";
        case PAREN_CLOSE: return "PAREN_CLOSE";
        default:          return "UNKNOWN";
    }
}

void	ft_print_token_list(t_token *token_list)
{
	int	i;

	i = 0;
	if (!token_list)
		printf("empty list!\n");
	else
	{
		while (token_list)
		{
			printf("node num %d:\n", i);
			printf("type: %s\n", token_type_to_str(token_list->type));
			printf("name: %s\n", token_list->name);
			token_list = token_list->next;
			i++;
		}
	}
}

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

t_token	*ft_lstnew_token(char *name, t_token_type type)
{
	t_token	*p;

	p = (t_token *)malloc(sizeof(t_token));
	if (!p)
		return (NULL);
	p->name = name;
	p->type = type;
	p->next = NULL;
	return (p);
}

t_token	*ft_new_metachar_token(char *line, int start_index)
{
	t_token	*token;
	
	token = (t_token *)malloc(sizeof(t_token));
	if (!token)
		error_exit("token malloc\n"); //fonction cleanup a coder
	token->name = ft_substr(line, start_index, 1);
	if (!token->name)
		error_exit("token->name malloc\n"); //fonction cleanup a coder
	if (line[start_index] == '|')
		token->type = PIPE;
	else if (line[start_index] == '<')
		token->type = REDIR_IN;
	else if (line[start_index] == '>')
		token->type = REDIR_OUT;
	else if (line[start_index] == '(')
		token->type = PAREN_OPEN;
	else if (line[start_index] == ')')
		token->type = PAREN_CLOSE;
	token->next = NULL;
	return (token);
}

t_token	*ft_new_word_token(char *line, int start, int end)
{
	t_token	*token;

	token = (t_token *)malloc(sizeof(t_token));
	if (!token)
		error_exit("token malloc\n"); //fonction cleanup a coder
	token->name = ft_substr(line, start, end - start);
	if (!token->name)
		error_exit("token->name malloc\n"); //fonction cleanup a coder
	token->type = WORD;
	token->next = NULL;
	return (token);
}

/*
* ajouter plus tard verif ||, &&, << et >>
*/
int	is_meta_char(char c)
{
	return (c == '|' || c == '<' || c == '>' || c == '(' || c == ')'
		|| c == ' ' || c == '\t' || c == '\n');
}

t_token	*lexer(char *line)
{
	t_token	*token_begin;
	t_token	*token;
	int		start_index;
	int		end_index;
	// int		status; // 0: normal, 1: in single quote, 2: in double quote
	
	
	start_index = 0;	
	end_index = 0;
	token_begin = NULL;
	while (line[end_index]) // mettre a jour avec start ou end_index
	{
		while (line[start_index] == ' ')
		{
			start_index++;
			end_index++;
		}			
		// if (is_meta_char(*line))
		// 	end_index++;
		while (line[end_index] && !is_meta_char(line[end_index])
			&& line[end_index] != '\'' && line[end_index] != '"')
			end_index++;
		if (line[end_index] && start_index == end_index) //token operator
		{
			token = ft_new_metachar_token(line, start_index);
			ft_lstadd_back_token(&token_begin, token);
			start_index++;
			end_index++;		
		}
		else if (line[end_index] && is_meta_char(line[end_index]))
		{
			token = ft_new_word_token(line, start_index, end_index); //pb de reassigner token plusieurs fois ?
			ft_lstadd_back_token(&token_begin, token);
			start_index = end_index;
		}
		// if (*line == '\'')
		// {
		// 	end_index++;
		// 	while (*line && *line != '\'')
		// 		end_index++;
		// 	token = (t_token *)malloc(sizeof(t_token));
		// 	if (!token)
		// 		error_exit("token malloc\n");
		// 	// token
		// 	ft_lstadd_back_token(&token_begin, token);
		// }
		// else if (*line == '"')
		// {
		// 	line++;
		// 	while (*line && *line != '"')
		// 		line++;
		// }
		// else if (*line == '|')
		// 	line++;
		// else if (*line == '<')
		// 	line++;
		// else if (*line == '>')
		// 	line++;
		// else
		// 	line++;
	}
	return (token_begin);
}

char	**mysh_split_line(char *line)
{
	int		buffer_size;
	int		position;
	char	**tokens;
	char	*token;

	buffer_size = MYSH_TOK_BUFFER_SIZE;
	position = 0;
	tokens = (char **)malloc(sizeof(char *) * buffer_size);
	token = strtok(line, MYSH_TOK_DELIM);
	while (token)
	{
		tokens[position++] = token;
		token = strtok(NULL, MYSH_TOK_DELIM);
	}
	tokens[position] = NULL;
	return (tokens);
}

int	main(void)
{
	char	*line;
	t_token	*token_list;

	line = readline("minishell>");
	token_list = lexer(line);
	ft_print_token_list(token_list);
	return (0);
}
