/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:40:57 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/02 19:12:46 by michel_32        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	ft_is_number(char *s)
{
	if (*s == '-' || '+')
		s++;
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
	printf("exit\n");
	if (argc == 1)
		error_exit(data->status, NULL, data);
	else if (!ft_is_number(argv[1]))
	{
		ft_putstr_fd("minishell: exit:", 2);
		ft_putstr_fd(argv[1], 2);
		error_exit(2, ": numeric argument required", data);
	}
	else if (argc == 2)
		error_exit(ft_atoi(argv[1]), NULL, data);
	else
		ft_putendl_fd("minishell: exit: too many arguments", 2);
	return (1);
}


