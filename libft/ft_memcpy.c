/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 15:10:41 by zhwu              #+#    #+#             */
/*   Updated: 2025/05/05 16:03:06 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <string.h>
#include <stdio.h>

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		((unsigned char *)dest)[i] = ((unsigned char *)src)[i];
		i++;
	}
	return (dest);
}
/*
int	main(void)
{
//	printf("%s\n", (char *)memcpy(((void *)0), ((void *)0), 5));
//	printf("%s\n", (char *)ft_memcpy(((void *)0), ((void *)0), 5));
//	printf("%s\n", (char *)memcpy(((void *)0), ((void *)0), 0));
//	printf("%s\n", (char *)ft_memcpy(((void *)0), ((void *)0), 0));
//	printf("%s\n", (char *)memcpy(((void *)0), ((void *)"abcdef"), 0));
//	printf("%s\n", (char *)ft_memcpy(((void *)0), ((void *)"abcdef"), 0));
//	printf("%s\n", (char *)memcpy(((void *)"abcdef"), ((void *)"abcdef"), 0));
//	printf("%s\n", (char *)ft_memcpy(((void *)"abcdef"), ((void *)"abcdef"), 0));
//	printf("%s\n", (char *)memcpy(((void *)0), ((void *)"abcdef"), 5));
//	printf("%s\n", (char *)ft_memcpy(((void *)0), ((void *)"abcdef"), 5));
//	printf("%s\n", (char *)memcpy(((void *)"abcdef"), ((void *)0), 5));
//	printf("%s\n", (char *)ft_memcpy(((void *)"abcdef"), ((void *)0), 5));
//	printf("%s\n", (char *)memcpy(((void *)"abcdef"), ((void *)0), 0));
//	printf("%s\n", (char *)ft_memcpy(((void *)"abcdef"), ((void *)0), 0));
	return (0);
}*/
