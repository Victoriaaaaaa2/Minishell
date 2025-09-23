/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_parts.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 13:32:07 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/23 18:08:59 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
/*
* bug: status always 0
*/
void	ft_create_part(t_data *data)
{
	t_part	*part;
	t_list	*new;

	part = (t_part *)malloc(sizeof(t_part));
	if (!part)
		error_exit("t_part malloc error");
	part->str = ft_substr(data->line, data->start_index,
		data->end_index - data->start_index);
	if (data->line[data->start_index] == '"')
		part->status = 2;
	else if (data->line[data->start_index] == '\'')
		part->status = 1;
	else
		part->status = 0;
	data->start_index = data->end_index;
	new = ft_lstnew(part);
	if (!new)
		error_exit("t_list for t_part malloc error");
	ft_lstadd_back(&data->part_begin, new);
}
