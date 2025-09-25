/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 13:32:43 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/25 18:12:27 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	jump_spaces(t_data *data)
{
	while (data->line[data->start_index] == ' ')
	{
		data->start_index++;
		data->end_index++;
	}
}

// bash reference manual definitions:
// control operator : && || | ( ) 
// metacharacter: space, \t, \n, |, &, (, ), <, >
// dont forget << and >> (control operator ? what kind of char is it ?) 
// abc&&efg
//(is_meta_char(data.line[data.end_index]) 
			// && data.start_index != 0 ) ||
t_data	lexer(char *line)
{
	t_data	data;

	init_data(&data, line);
	while (data.line[data.end_index]) // mettre a jour avec start ou end_index
	{	
		jump_spaces(&data);
		while (data.line[data.end_index] && !is_meta_char(data.line[data.end_index])
			&& data.line[data.end_index] != '\'' && data.line[data.end_index] != '"')
			data.end_index++;
		if (data.start_index != data.end_index) // means that it's not a metachar
			ft_create_part(&data); // he'll'"ll"o -> part he  plus tard  part o
		if (data.line[data.end_index] && data.line[data.start_index] == '\'')
			handle_single_quotes(&data);// he'll'"ll"o -> part 'll'
		if (data.line[data.end_index] && data.line[data.start_index] == '"')
			handle_double_quotes(&data);	// he'll'"ll"o -> part "ll"
		if (!data.line[data.end_index] || (is_meta_char(data.line[data.end_index])
			&& data.end_index > 0 && !is_meta_char(data.line[data.end_index - 1])))
			create_word(&data); //create word from parts or not
		if (is_meta_char(data.line[data.end_index]) && data.line[data.end_index] != ' ')
			create_token_operator(&data);
	}
	return (data);
}

// char	**mysh_split_line(char *line)
// {
// 	int		buffer_size;
// 	int		position;
// 	char	**tokens;
// 	char	*token;

// 	buffer_size = MYSH_TOK_BUFFER_SIZE;
// 	position = 0;
// 	tokens = (char **)malloc(sizeof(char *) * buffer_size);
// 	token = strtok(line, MYSH_TOK_DELIM);
// 	while (token)
// 	{
// 		tokens[position++] = token;
// 		token = strtok(NULL, MYSH_TOK_DELIM);
// 	}
// 	tokens[position] = NULL;
// 	return (tokens);
// }

