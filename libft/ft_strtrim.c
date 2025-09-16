/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 13:54:56 by zhwu              #+#    #+#             */
/*   Updated: 2025/08/05 21:00:36 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	is_set(char c, char const *set)
{
	while (*set)
	{
		if (*set == c)
			return (1);
		set++;
	}
	return (0);
}

static size_t	length(char const *s1, char const *set)
{
	int	i;
	int	len;
	int	res;

	i = 0;
	len = ft_strlen(s1);
	res = 0;
	while (s1[i] && is_set(s1[i], set))
		i++;
	len -= i;
	while (s1[i])
	{
		if (!is_set(s1[i], set))
			res = 1;
		i++;
	}
	if (res == 1)
	{
		i--;
		while (is_set(s1[i], set))
			i--;
	len -= (ft_strlen(s1) - (i + 1));
	}
	return (len);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	char	*str;
	size_t	i;
	size_t	len;

	i = 0;
	len = length(s1, set);
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	while (*s1)
	{
		while (is_set(*s1, set))
			s1++;
		while (i < len)
		{
			str[i] = *s1;
			i++;
			s1++;
		}
		s1++;
	}
	str[i] = '\0';
	return (str);
}
