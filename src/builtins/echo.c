/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 12:07:38 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/07 17:55:17 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// int	is_option_n(char *arg)
// {
// 	if (!ft_strncmp(arg, "-n", 2))
// 	{
// 		arg += 2;
// 		while (*arg && *arg == 'n')
// 			arg++;
// 		if (!*arg)
// 			return (1);
// 	}
// 	return (0);
// }

int	ft_echo_builtin(char **argv)
{
	int	i;
	int	hyphen_n;

	i = 1;
	hyphen_n = 0;
	if (!argv[i])
		return (ft_putchar('\n'), 0);
	if (!ft_strncmp(argv[i], "-n", 3))
	{
		hyphen_n = 1;
		while (argv[i] && !ft_strncmp(argv[i], "-n", 3))
			i++;
	}
	while (argv[i])
	{
		ft_putstr_fd(argv[i], 1);
		if (argv[i + 1])
			ft_putchar(' ');
		i++;
	}
	if (!hyphen_n)
		ft_putchar('\n');
	return (0);
}
