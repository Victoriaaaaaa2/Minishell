/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_parts.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 13:32:07 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/22 17:56:50 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_create_part(t_data *data, t_list **part_begin)
{
	t_part	*part;
	t_list	*new;

	part = malloc(sizeof(t_part));
	if (!part)
		error_exit("t_part malloc error");
	part->str = ft_substr(data->line, data->start_index,
		data->end_index - data->start_index);
	if (data->line[data->end_index] == '"')
		part->status = 2;
	else if (data->line[data->end_index] == '\'')
		part->status = 1;
	else
		part->status = 0;
	new = ft_lstnew(part);
	if (!new)
		error_exit("t_list for t_part malloc error");
	ft_lstadd_back(part_begin, new);
}
