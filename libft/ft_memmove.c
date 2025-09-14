/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 15:24:06 by zhwu              #+#    #+#             */
/*   Updated: 2025/05/05 16:07:53 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <string.h>
#include <stdio.h>

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t	i;

	i = 0;
	if (src == dest)
		return (dest);
	else if (src < dest)
	{
		while (n--)
			((unsigned char *)dest)[n] = ((unsigned char *)src)[n];
	}
	else
	{
		while (i < n)
		{
			((unsigned char *)dest)[i] = ((unsigned char *)src)[i];
			i++;
		}
	}
	return (dest);
}	
/*
int	main(void)
{
//	printf("%s\n", (char *)memmove(((void *)0), ((void *)0), 5));
//	printf("%s\n", (char *)ft_memmove(((void *)0), ((void *)0), 5));
//	printf("%s\n", (char *)memmove(((void *)0), ((void *)0), 0));
//	printf("%s\n", (char *)ft_memmove(((void *)0), ((void *)0), 0));
//	printf("%s\n", (char *)memmove(((void *)0), ((void *)"abcdef"), 0));
//	printf("%s\n", (char *)ft_memmove(((void *)0), ((void *)"abcdef"), 0));
//	printf("%s\n", (char *)memmove(((void *)"abcdef"), ((void *)"abcdef"), 0));
//	printf("%s\n", (char *)ft_memmove(((void *)"abcdef"), ((void *)"abcdef"), 0));
//	printf("%s\n", (char *)memmove(((void *)0), ((void *)"abcdef"), 5));
//	printf("%s\n", (char *)ft_memmove(((void *)0), ((void *)"abcdef"), 5));
//	printf("%s\n", (char *)memmove(((void *)"abcdef"), ((void *)0), 5));
//	printf("%s\n", (char *)ft_memmove(((void *)"abcdef"), ((void *)0), 5));
//	printf("%s\n", (char *)memmove(((void *)"abcdef"), ((void *)0), 0));
	printf("%s\n", (char *)ft_memmove(((void *)"abcdef"), ((void *)0), 0));
	return (0);
}*/
