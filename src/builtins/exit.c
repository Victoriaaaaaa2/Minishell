/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 17:40:57 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/27 17:40:02 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	ft_is_out_of_range(int is_negative, long long res, char *s)
{
	if (is_negative == 1 && (res > (LONG_MAX - (*s - '0')) / 10))
		return (1);
	if (is_negative == -1 && (-res < (LONG_MIN + (*s - '0')) / 10))
		return (1);
	return (0);
}

static int	ft_is_number(char *s)
{
	long long	res;
	int			is_negative;

	res = 0;
	is_negative = 1;
	if (!*s)
		return (0);
	while (*s == 32 || (*s >= 9 && *s <= 13))
		s++;
	if (*s == '+' || *s == '-')
	{
		if (*s == '-')
			is_negative = -is_negative;
		s++;
	}
	while (*s >= '0' && *s <= '9')
	{
		if (ft_is_out_of_range(is_negative, res, s))
			return (0);
		res = res * 10 + *s - '0';
		s++;
	}
	if (*s && !ft_isdigit(*s))
		return (0);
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
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(argv[1], 2);
		ft_exit_msh(2, ": numeric argument required", data);
	}
	else if (argc == 2)
	{
		ft_exit_msh(ft_atol(argv[1]), NULL, data);
	}
	else
		ft_putendl_fd("minishell: exit: too many arguments", 2);
	return (1);
}
