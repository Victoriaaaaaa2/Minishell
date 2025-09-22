/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 13:32:43 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/22 18:08:47 by zhwu             ###   ########.fr       */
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

void	handle_single_quote(t_data *data, t_list **part_begin)
{
	data->start_index++;
	data->end_index++;
	while (data->line[data->end_index] && data->line[data->end_index] != '\'')
		data->end_index++;
	if (!data->line[data->end_index])
		error_exit("single quote not closed\n");
	if (data->line[data->end_index] == '\'')
	{
		//create_part() a la place
		// '' ""
		ft_create_part(data, part_begin);
		data->end_index++;
		data->start_index = data->end_index;
	}
}

void	create_word(t_data *data)
{
	data->token = ft_new_word_token(data->line, data->start_index, data->end_index); 
	//pb de reassigner token plusieurs fois ?
	ft_lstadd_back_token(&data->token_begin, data->token);
	data->start_index = data->end_index;
}

void	create_token_operator(t_data *data)
{
	data->token = ft_new_metachar_token(data->line, data->start_index);
	ft_lstadd_back_token(&data->token_begin, data->token);
	data->start_index++;
	data->end_index++;	
}

t_token	*lexer(char *line)
{
	t_data	data;
	t_list	*part_begin;
	// int		status; // 0: normal, 1: in single quote, 2: in double quote

	data.line = line;
	data.start_index = 0;
	data.end_index = 0;
	data.token_begin = NULL;
	part_begin = NULL;
	while (data.line[data.end_index]) // mettre a jour avec start ou end_index
	{	
		jump_spaces(&data);
		while (data.line[data.end_index] && !is_meta_char(data.line[data.end_index])
			&& data.line[data.end_index] != '\'' && data.line[data.end_index] != '"')
			data.end_index++;
		if (data.line[data.end_index] && data.start_index != data.end_index
			&& (data.line[data.end_index] == '\'' || data.line[data.end_index] == '"'))
			ft_create_part(&data, &part_begin);
			// he"ll"o -> part he
		if (data.line[data.end_index] && data.line[data.start_index] == '\'')
			handle_single_quote(&data, &part_begin);
		// else if (data.line[data.end_index] && data.line[data.start_index] == '"')
		// 		handle_double_quotes(&data);	
		if (data.line[data.end_index] && is_meta_char(data.line[data.end_index]))
			create_word(&data); //create word from parts or not
		if (data.line[data.end_index] && data.start_index == data.end_index
			&& is_token_operator(data.line[data.end_index])) //token operator
		// && if is_token_operator(end_index) 
		// si j'ai des parties -> create_word	
			create_token_operator(&data);
		
// token operator : < > << >> && || | ( ) 
// he'll'dfw -> cas ou start_index != end_index -> part he part ll et dfw en cours
// helldfw
// he
// ll hg""""""ui""""op hguiop token word
//dfw
// yes
// line -> espace 
// -> strjoin des part et dfw en cours 
//  he'll' o -> part he part ll -> strjoin des part
// he'll'< -> create word hell et token_operator <
// he'll'o 
// < -> create token_operator <
// -> ll
// -> o
// word_building = 0 || 1
// str[i - 1] == !is_meta_char
// apres le quote de fin meta char ou pas
// strjoin 
// s_part
// e unquto
// ch dquote
// o
// space \t \n |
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

