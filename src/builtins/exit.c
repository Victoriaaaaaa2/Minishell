/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:40:57 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/08 21:40:31 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	ft_is_number(char *s)
{
	if (!*s)
		return (0);
	if (*s == '-' || *s == '+')
		s++;
	while (*s)
	{
		if (!ft_isdigit(*s))
			return (0);
		s++;
	}
	return (1);
}

int	ft_exit_builtin(int argc, char **argv, t_data *data, int is_child)
{
	if (!is_child && isatty(STDIN_FILENO) && isatty(STDERR_FILENO))
		write(2, "exit\n", 5);
	if (argc == 1)
		ft_exit_msh(data->status, NULL, data);
	else if (!ft_is_number(argv[1]))
	{
		ft_putstr_fd("minishell: exit:", 2);
		ft_putstr_fd(argv[1], 2);
		ft_exit_msh(2, ": numeric argument required", data);
	}
	else if (argc == 2)
		ft_exit_msh(ft_atoi(argv[1]), NULL, data);
	else
		ft_putendl_fd("minishell: exit: too many arguments", 2);
	return (1);
}


