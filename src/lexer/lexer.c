/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:49:32 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/10 19:09:29 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	jump_spaces(t_data *data)
{
	while (data->line[data->cur] == ' '
		|| (data->line[data->cur] >= 9 && data->line[data->cur] <= 13))
		data->cur++;
}

static int	create_word(t_data *data)
{
	t_tkn	*new;

	new = ft_new_word_token(data);
	if (!new)
		return (-1);
	data->token = ft_lstnew(new);
	if (!data->token)
	{
		ft_free_token(new);
		ft_exit_msh(EXIT_FAILURE, "data->token malloc error in create_word", data);
	}
	ft_lstadd_back(&data->token_begin, data->token);
	// data->building_word = 0;
	return (0);
}

static void	create_token_operator(t_data *data)
{
	t_tkn	*new;

	if ((data->line[data->cur] == '&' && data->line[data->cur + 1] == '&')
		|| (data->line[data->cur] == '|' && data->line[data->cur + 1] == '|')
		|| (data->line[data->cur] == '<' && data->line[data->cur + 1] == '<')
		|| (data->line[data->cur] == '>' && data->line[data->cur + 1] == '>'))
	{
		new = ft_new_token(data);
		data->token = ft_lstnew(new);
		if (!data->token)
		{
			ft_free_token(new);
			ft_exit_msh(EXIT_FAILURE, "malloc error in create_token_operator", data);
		}
		ft_lstadd_back(&data->token_begin, data->token);
		data->cur++;
	}
	else
	{
		new = ft_new_metachar_token(data);
		data->token = ft_lstnew(new);
		if (!data->token)
		{
			ft_free_token(new);
			ft_exit_msh(EXIT_FAILURE, "malloc error in create_token_operator", data);
		}
		ft_lstadd_back(&data->token_begin, data->token);
	}
	data->cur++;
}

int	lexer(t_data *data)
{
	while (data->line[data->cur])
	{
		jump_spaces(data);
		if (data->line[data->cur] && (is_single_and(data->line, data->cur)
				|| !is_meta_char(data->line[data->cur])))
		{
			if (create_word(data) == -1)
				return (-1);
		}
		else if (data->line[data->cur] && data->line[data->cur] != ' ')
			create_token_operator(data);
	}
	return (0);
}
