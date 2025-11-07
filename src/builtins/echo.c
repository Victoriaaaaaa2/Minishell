/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 12:07:38 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/07 14:21:45 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_option_n(char *arg)
{
	if (!ft_strncmp(arg, "-n", 2))
	{
		arg += 2;
		while (*arg && *arg == 'n')
			arg++;
		if (!*arg)
			return (1);
	}
	return (0);
}

int	ft_echo_builtin(char **argv)
{
	int	i;

	if (!argv[1])
		return (ft_putchar('\n'), 0);
	if (is_option_n(argv[1]) && argv[2])
		i = 2;
	else
		i = 1;
	while (argv[i])
	{
		ft_putstr_fd(argv[i], 1);
		if (argv[i + 1])
			ft_putchar(' ');
		i++;
	}
	if (ft_strncmp(argv[1], "-n", 3))
		ft_putchar('\n');
	return (0);
}
