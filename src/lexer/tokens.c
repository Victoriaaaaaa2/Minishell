/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 13:32:07 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/29 21:12:04 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
/*
* bug: status always 0
* fixed with status in data
*/
void	ft_create_part(t_data *data)
{
	t_part	*part;
	t_list	*new;
	// int		status; // 0: normal, 1: in single quote, 2: in double quote

	part = (t_part *)malloc(sizeof(t_part));
	if (!part)
		error_exit("t_part malloc error\n", data);
	part->str = ft_substr(data->line, data->start_index,
		data->end_index - data->start_index);
	if (!part->str)
		error_exit("ft_create_part: part->str malloc error\n", data);
	part->status = data->status;
	data->start_index = data->end_index;
	new = ft_lstnew(part);
	if (!new)
		error_exit("t_list for t_part malloc error\n", data);
	ft_lstadd_back(&data->part_begin, new);
	data->status = 0;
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
	data->status = 1;
	while (data->line[data->end_index] && data->line[data->end_index] != '\'')
	{
		if (!is_valid_char(data->line[data->end_index]))
			error_exit("invalid char\n", data);
		data->end_index++;
	}
	if (!data->line[data->end_index])
		error_exit("single quote not closed\n", data);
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
	data->status = 2;
	while (data->line[data->end_index] && data->line[data->end_index] != '"')
	{
		if (!is_valid_char(data->line[data->end_index]))
			error_exit("invalid char\n", data);
		data->end_index++;
	}
	if (!data->line[data->end_index])
		error_exit("double quote not closed\n", data);
	if (data->line[data->end_index] == '"')
	{
		ft_create_part(data);
		data->end_index++;
		data->start_index = data->end_index;
	}
}

void	create_word(t_data *data)
{
	// printf("create word\n");
	data->token = ft_new_word_token(data);
	//pb de reassigner token plusieurs fois ? il est deja addback
	ft_lstadd_back_token(&data->token_begin, data->token);
}

// control operator : &&a || | ( )
void	create_token_operator(t_data *data)
{
	if ((data->line[data->end_index] == '&' && data->line[data->end_index + 1] == '&')
		|| (data->line[data->end_index] == '|' && data->line[data->end_index + 1] == '|')
		|| (data->line[data->end_index] == '<' && data->line[data->end_index + 1] == '<')
		|| (data->line[data->end_index] == '>' && data->line[data->end_index + 1] == '>'))
	{
		data->token = ft_lstnew_token(data);
		ft_lstadd_back_token(&data->token_begin, data->token);
		data->start_index++;
		data->end_index++;
	}
	else
	{
		data->token = ft_new_metachar_token(data);
		ft_lstadd_back_token(&data->token_begin, data->token);
	}
	data->start_index++;
	data->end_index++;
}
