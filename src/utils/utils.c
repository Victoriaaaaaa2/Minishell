/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:17:25 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/24 16:32:17 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	error_exit(char *msg, t_data *data)
{
	if (data->part_begin)
		ft_lstclear(&data->part_begin, free);
	if (data->token_begin)
		ft_lstclear_token(&data->token_begin);
	free(data->line);
	write(2, msg, ft_strlen(msg));
	exit(EXIT_FAILURE);
}

