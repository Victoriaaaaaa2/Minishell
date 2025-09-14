/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 17:38:10 by zhwu              #+#    #+#             */
/*   Updated: 2025/04/30 15:40:40 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	length(int n)
{
	size_t	i;
	long	j;

	j = n;
	i = 0;
	if (j == 0)
		i++;
	if (j < 0)
	{
		i++;
		j = -j;
	}
	while (j)
	{
		j /= 10;
		i++;
	}
	return (i);
}

char	*ft_itoa(int n)
{
	char	*str;
	size_t	i;
	long	j;

	i = length(n);
	j = n;
	str = (char *)malloc(sizeof(char) * (i + 1));
	if (!str)
		return (NULL);
	str[i] = '\0';
	i--;
	if (j == 0)
		str[0] = '0';
	if (j < 0)
	{
		str[0] = '-';
		j = -j;
	}
	while (j)
	{
		str[i] = j % 10 + '0';
		j /= 10;
		i--;
	}
	return (str);
}
