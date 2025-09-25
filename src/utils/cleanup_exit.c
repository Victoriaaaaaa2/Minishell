/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:17:25 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/25 15:24:38 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_lstclear_part(t_list **part_begin)
{
	t_list	*next;

	if (!(*part_begin))
		return ;
	while (*part_begin)
	{
		next = (*part_begin)->next;
		if (((t_part *)((*part_begin)->content))->str)
			free(((t_part *)((*part_begin)->content))->str);
		free((*part_begin)->content);
		free(*part_begin);
		*part_begin = next;
	}
	*part_begin = NULL;
}

void ft_lstclear_token(t_token **token_list)
{
	t_token	*next;

	if (!(*token_list))
		return ;
	while (*token_list)
	{
		next = (*token_list)->next;
		free((*token_list)->name);
		if ((*token_list)->part_begin)
			ft_lstclear_part(&((*token_list)->part_begin));
		free(*token_list);
		*token_list = next;
	}
	*token_list = NULL;
}

void	error_exit(char *msg, t_data *data)
{
	if (data->part_begin)
		ft_lstclear_part(&data->part_begin);
	if (data->token_begin)
		ft_lstclear_token(&data->token_begin);
	free(data->line);
	write(2, msg, ft_strlen(msg));
	exit(EXIT_FAILURE);
}

