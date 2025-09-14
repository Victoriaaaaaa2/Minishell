/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 14:14:23 by zhwu              #+#    #+#             */
/*   Updated: 2025/05/04 15:08:33 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	word_count(char const *s, char c)
{
	size_t	i;

	i = 0;
	while (*s && *s == c)
		s++;
	while (*s)
	{
		if (*s != c && (*(s + 1) == c || !*(s + 1)))
			i++;
		s++;
	}
	return (i);
}

static int	strlength(char const *s, char c)
{
	int	i;

	i = 0;
	while (*s != c && *s)
	{
		i++;
		s++;
	}
	return (i);
}

static char	*ft_dup(char const *s, char c)
{
	size_t	i;
	char	*str;

	str = (char *)malloc(sizeof(char) * (strlength(s, c) + 1));
	if (!str)
		return (NULL);
	i = 0;
	while (*s != c && *s)
	{
		str[i] = *s;
		s++;
		i++;
	}
	str[i] = '\0';
	return (str);
}

static char	**ft_free(char **a, int i)
{
	while (i >= 0)
	{
		free(a[i]);
		i--;
	}
	free(a);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	char	**a;
	int		i;
	size_t	n;

	i = 0;
	n = word_count(s, c);
	a = (char **)malloc(sizeof(char *) * (n + 1));
	if (!a)
		return (NULL);
	while (*s)
	{
		while (*s == c)
			s++;
		if (*s)
		{
			a[i] = ft_dup(s, c);
			if (a[i] == NULL)
				return (ft_free(a, i - 1));
		}
		while (*s && *s != c)
			s++;
		i++;
	}
	a[n] = NULL;
	return (a);
}
