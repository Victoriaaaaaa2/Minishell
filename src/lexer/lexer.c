/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Victoria <Victoria@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 13:32:43 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/18 11:14:22 by Victoria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
/*
void	lexer(char *line)
{
	t_list	*tokens;
	t_token	*token;
	
	tokens = NULL;
	while (*line)
	{
		if (*line == ' ')
			line++;
		else if (*line == '\'')
		{
			line++;
			while (*line && *line != '\'')
				line++;
			token = (t_token *)malloc(sizeof(t_token));
			if (!token)
				error_exit("token malloc\n");
			token->argv = ft_strdup
			ft_lstadd_back(&tokens, ft_lstnew(ft_strdup(line)));
		}
		else if (*line == '"')
		{
			line++;
			while (*line && *line != '"')
				line++;
		}
		else if (*line == '|')
			line++;
		else if (*line == '<')
			line++;
		else if (*line == '>')
			line++;
		else
			line++;
	}
}
*/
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
