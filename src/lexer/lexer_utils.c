/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 14:20:07 by michel_32         #+#    #+#             */
/*   Updated: 2025/10/29 14:20:15 by michel_32        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_meta_char(char c)
{
	return (c == '|' || c == '<' || c == '>' || c == '(' || c == ')'
		|| c == ' ' || c == '\t' || c == '\n' || c == '&');
}

int	is_single_and(char *str, int i)
{
	if (str[i] == '&' && (!str[i + 1] || str[i + 1] != '&'))
		return (1);
	else
		return (0);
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
