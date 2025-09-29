/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 12:51:53 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/26 17:33:23 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
/*
// bash reference manual definitions:
// control operator : && || | ( ), newline
// metacharacter: space, \t, \n, |, &, (, ), <, >
// dont forget << and >> (control operator ? what kind of char is it ?) 
// abc&&efg
*/

void	init_data(t_data *data, char *line)
{
	data->line = line;
	data->start_index = 0;
	data->end_index = 0;
	data->status = 0;
	data->token_begin = NULL;
	data->part_begin = NULL;
}

/*
* ajouter plus tard verif ||, &&, << et >>
*/
int	is_meta_char(char c)
{
	return (c == '|' || c == '<' || c == '>' || c == '(' || c == ')'
		|| c == ' ' || c == '\t' || c == '\n' || c == '&');
}

int	is_control_operator(char c)
{
	return (c == '\n' || c == '|' || c == '&' || c == '(' || c == ')');
}

int	is_valid_char(char c)
{
	if (c == '\t' || c == '\n')
		return (1);
	if (c >= 0x20 && c <= 0x7E)
		return (1);
	return (0);
}
