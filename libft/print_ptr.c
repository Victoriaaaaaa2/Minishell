/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_ptr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 12:38:37 by zhwu              #+#    #+#             */
/*   Updated: 2025/08/05 21:01:25 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

int	length(void *ptr)
{
	unsigned long	n;
	int				i;

	i = 0;
	n = (unsigned long)ptr;
	if (n == 0)
		i = 5;
	while (n)
	{
		i++;
		n /= 16;
	}
	return (i);
}

char	*string(void *ptr)
{
	unsigned long	n;
	char			*buffer;
	int				len;
	char			*digits;

	n = (unsigned long)ptr;
	len = length(ptr);
	buffer = (char *)malloc(sizeof(char) * (len + 1));
	if (!buffer)
		return (0);
	digits = "0123456789abcdef";
	buffer[len] = '\0';
	while (n)
	{
		buffer[--len] = digits[n % 16];
		n /= 16;
	}
	return (buffer);
}

int	print_ptr(void *ptr, t_format f)
{
	char			*buffer;
	int				len;
	int				count;

	buffer = string(ptr);
	if (!buffer)
		return (0);
	count = 0;
	len = length(ptr);
	if (ptr)
		len += 2;
	if (!f.left_justify && f.width > len)
		count += print_padding(f.width - len, ' ');
	if (ptr)
	{
		count += write(1, "0x", 2);
		count += write(1, buffer, len - 2);
	}
	else
		count += write(1, "(nil)", 5);
	if (f.left_justify && f.width > len)
		count += print_padding(f.width - len, ' ');
	return (free(buffer), count);
}
