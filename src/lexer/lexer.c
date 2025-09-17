/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 13:32:43 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/17 14:27:27 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"




// char	**ft_strtok(char *line)
// {
	
// }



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
