/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   count_tokens.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 12:07:43 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/17 17:19:19 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// int	count_parentheses(const char *input)
// {
// 	int	open;
// 	int	close;

// 	open = 0;
// 	close = 0;
// 	while (*input)
// 	{
// 		if (*input == '(')
// 			open++;
// 		if (*input == ')')
// 			close++;
// 		input++;
// 	}
// 	if (open == close)
// 		return (open);
// 	else
// 		return (-1);
// }

// int	count_quotes(const char *input)
// {
// 	int	count;

// 	count = 0;
// 	while (*input)
// 	{
// 		if (*input == '"')
// 			count++;
// 		input++;
// 	}
// 	if (count % 2)
// 		return (-1);
// 	return (count / 2);	
// }

// int	count_tokens(const char *input)
// {
// 	int	count;

// 	count = 0;
// 	if (count_parentheses == -1 || count_quotes == -1)
// 		return (-1);
// 	count += count_parentheses(input);
// 	count += count_quotes(input);
// 	while (*input)
// 	{
// 		if (*input == '&' && *(input + 1) == '&')
// 			count++;
// 		if (*input == '|' && *(input + 1) == '|')
// 			count++;
// 		if (*input == '>')
// 			count++;
// 		if (*input == '"')
// 		{
// 			input++;
// 			while (*input != '"')
// 				input++;
// 		}
// 		input++;
// 	}
// 	return (count);
// }
