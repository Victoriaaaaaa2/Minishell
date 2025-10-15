/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:40:57 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/15 15:42:42 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_is_number(char *s)
{
	while (*s)
	{
		if (!ft_isdigit(*s))
			return (0);
		s++;
	}
	return (1);
}

int	ft_exit(int argc, char **argv, t_data *data)
{
	if (argc > 2)
	{
		ft_putendl_fd("minishell: exit: too many arguments", 2);
		return (0);
	}
	else if (argc == 1)
	{
		ft_clean_up(data);
		exit(g_exit_status);
	}
	else if (!ft_is_number(argv[1]))
	{
		ft_clean_up(data);
		ft_putendl_fd("minishell: exit: numeric argument required", 2);
		return (255);
	}
	else
	{
		ft_clean_up(data);
		exit(ft_atoi(argv[1]));
	}
}
