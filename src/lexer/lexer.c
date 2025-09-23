/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 13:32:43 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/23 17:52:34 by zhwu             ###   ########.fr       */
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
/*
* normalement gestion '' ok 
* The function creates a part with the string inside the single quotes. 
* For '', a '\0' part is created.   
*/
void	handle_single_quotes(t_data *data)
{
	data->start_index++;
	data->end_index++;
	while (data->line[data->end_index] && data->line[data->end_index] != '\'')
		data->end_index++;
	if (!data->line[data->end_index])
		error_exit("single quote not closed\n");
	if (data->line[data->end_index] == '\'')
	{
		ft_create_part(data);
		data->end_index++;
		data->start_index = data->end_index;
	}
}

void	handle_double_quotes(t_data *data)
{
	data->start_index++;
	data->end_index++;
	while (data->line[data->end_index] && data->line[data->end_index] != '"')
		data->end_index++;
	if (!data->line[data->end_index])
		error_exit("double quote not closed\n");
	if (data->line[data->end_index] == '"')
	{
		ft_create_part(data);
		data->end_index++;
		data->start_index = data->end_index;
	}
}

void	create_word(t_data *data)
{
	printf("create word\n");
	data->token = ft_new_word_token(&(data->part_begin)); 
	//pb de reassigner token plusieurs fois ?
	ft_lstadd_back_token(&data->token_begin, data->token);
}

void	create_token_operator(t_data *data)
{
	t_token	*token;

	token = (t_token *)malloc(sizeof(t_token));
	if (!token)
		error_exit("malloc error");
	data->token = ft_new_metachar_token(data->line, data->start_index);
	ft_lstadd_back_token(&data->token_begin, data->token);
	data->start_index++;
	data->end_index++;	
}
// bash reference manual definitions:
// control operator : && || | ( ) 
// metacharacter: space, \t, \n, |, &, (, ), <, >
// dont forget << and >> (control operator ? what kind of char is it ?) 
// abc&&efg
t_token	*lexer(char *line)
{
	t_data	data;
	// int		status; // 0: normal, 1: in single quote, 2: in double quote

	data.line = line;
	data.start_index = 0;
	data.end_index = 0;
	data.token_begin = NULL;
	data.part_begin = NULL;
	while (data.line[data.end_index]) // mettre a jour avec start ou end_index
	{	
		jump_spaces(&data);
		while (data.line[data.end_index] && !is_meta_char(data.line[data.end_index])
			&& data.line[data.end_index] != '\'' && data.line[data.end_index] != '"')
			data.end_index++;
		if (data.start_index != data.end_index) // means that it's not a metachar
			ft_create_part(&data); // he'll'"ll"o -> part he  plus tard  part o
		ft_print_part_list(data.part_begin);
		if (data.line[data.end_index] && data.line[data.start_index] == '\'')
			handle_single_quotes(&data);// he'll'"ll"o -> part 'll'
		ft_print_part_list(data.part_begin);
		if (data.line[data.end_index] && data.line[data.start_index] == '"')
			handle_double_quotes(&data);	// he'll'"ll"o -> part "ll"
		if (!data.line[data.end_index] || is_meta_char(data.line[data.end_index]))
			create_word(&data); //create word from parts or not
		if (is_meta_char(data.line[data.end_index]))
			create_token_operator(&data);
	}
	return (data.token_begin);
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

