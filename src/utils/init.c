/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 21:11:19 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/02 21:12:14 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	init_data(t_data *data, char *line)
{
	data->line = line;
    data->token_begin = NULL;
    data->token = NULL;
	data->cur = 0;
	data->building_word = 0;
	data->status = 0;
	data->part_begin = NULL;
	data->ast = NULL;
}
