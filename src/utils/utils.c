/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 20:02:12 by zhwu              #+#    #+#             */
/*   Updated: 2025/12/01 16:22:58 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s2)
	{
		if (*s1 != *s2)
			return (*(unsigned char *)s1 - *(unsigned char *)s2);
		s1++;
		s2++;
	}
	return (*(unsigned char *)s1 - *(unsigned char *)s2);
}

long	ft_atol(const char *nptr)
{
	long	ret;
	int		is_negative;

	ret = 0;
	is_negative = 1;
	while (*nptr == 32 || (*nptr >= 9 && *nptr <= 13))
		nptr++;
	if (*nptr == '+' || *nptr == '-')
	{
		if (*nptr == '-')
			is_negative = -is_negative;
		nptr++;
	}
	while (*nptr >= '0' && *nptr <= '9')
	{
		ret = ret * 10 + *nptr - '0';
		nptr++;
	}
	return (ret * is_negative);
}

t_list	*dup_lstnew_check(const char *s, t_data *data)
{
	char	*content;
	t_list	*res;

	content = ft_strdup(s);
	if (!content)
	{
		data->malloc_failed = 1;
		return (NULL);
	}
	res = ft_lstnew(content);
	if (!res)
	{
		free(content);
		data->malloc_failed = 1;
		return (NULL);
	}
	return (res);
}

int	ft_isspace(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}

t_list	*lstnew_and_check(char *content, char *msg, t_data *data)
{
	t_list	*res;

	res = ft_lstnew(content);
	if (!res)
	{
		free(content);
		ft_exit_msh(1, msg, data);
	}
	return (res);
}
