/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 12:37:25 by zhwu              #+#    #+#             */
/*   Updated: 2025/08/11 20:03:11 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_len(int n, t_format *f)
{
	int	i;

	i = 0;
	if (n == 0)
		i = 1;
	if ((*f).precision_set && (*f).precision == 0 && n == 0)
		i = 0;
	if (n < 0 || (*f).plus_sign == 1)
	{
		i++;
		(*f).precision++;
		(*f).space_sign = 0;
	}
	while (n)
	{
		n /= 10;
		i++;
	}
	return (i);
}

int	ft_ulen(int n, t_format f)
{
	int	i;

	i = 0;
	if (n == 0)
		i = 1;
	if (f.precision_set && f.precision == 0 && n == 0)
		i = 0;
	while (n)
	{
		n /= 10;
		i++;
	}
	return (i);
}

char	*ft_uitoa(int n, t_format f)
{
	char	*s;
	long	i;
	int		len;

	len = ft_ulen(n, f);
	i = n;
	if (i < 0)
		i = -i;
	s = (char *)malloc(sizeof(char) * (len + 1));
	if (!s)
		return (0);
	s[len] = '\0';
	if (i == 0 && len == 1)
		s[0] = '0';
	while (i)
	{
		s[--len] = i % 10 + 48;
		i /= 10;
	}
	return (s);
}

void	ft_putchar(char c)
{
	write(1, &c, 1);
}
/*
void	ft_bzero(void *s, size_t n)
{
	while (n--)
		((unsigned char *)s)[n] = '\0';
}*/
