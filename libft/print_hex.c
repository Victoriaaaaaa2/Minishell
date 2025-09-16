/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_hex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 12:34:38 by zhwu              #+#    #+#             */
/*   Updated: 2025/08/05 21:01:12 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

int	hex_len(unsigned int n, t_format f)
{
	int	i;

	i = 0;
	if (n == 0)
		i = 1;
	if (f.precision_set && f.precision == 0 && n == 0)
		i = 0;
	while (n)
	{
		n /= 16;
		i++;
	}
	return (i);
}

char	*htoa(unsigned int n, int upper, t_format f)
{
	int		len;
	char	*s;
	char	*digits;

	len = hex_len(n, f);
	if (upper)
		digits = "0123456789ABCDEF";
	else
		digits = "0123456789abcdef";
	s = (char *)malloc(sizeof(char) * (len + 1));
	if (!s)
		return (0);
	s[len] = '\0';
	if (n == 0)
		s[0] = '0';
	while (n)
	{
		s[--len] = digits[n % 16];
		n /= 16;
	}
	return (s);
}

int	count_hex_after(t_format f, int len)
{
	int		count;

	count = 0;
	if (f.left_justify && f.precision > len)
		count += print_padding(f.width - f.precision, ' ');
	else if (f.left_justify)
		count += print_padding(f.width - len, ' ');
	return (count);
}

int	count_hex_total(unsigned int n, int upper, t_format f, int len)
{
	int		count;
	char	*buffer;

	count = 0;
	buffer = htoa(n, upper, f);
	if (!buffer && !n)
		return (0);
	if (f.alt_form && n)
		f.width -= 2;
	if (!f.left_justify && f.precision > len)
		count += print_padding(f.width - f.precision, ' ');
	else if (!f.left_justify && (!f.zero_padding || f.precision_set))
		count += print_padding(f.width - len, ' ');
	if (f.alt_form && upper && n)
		count += write(1, "0X", 2);
	if (f.alt_form && !upper && n)
		count += write(1, "0x", 2);
	if (!f.left_justify && f.zero_padding && !f.precision_set)
		count += print_padding(f.width - len, '0');
	else
		count += print_padding(f.precision - len, '0');
	count += write(1, buffer, len);
	if (buffer)
		free(buffer);
	return (count + count_hex_after(f, len));
}

int	print_hex(unsigned int n, int upper, t_format f)
{
	int		count;
	int		len;

	count = 0;
	len = hex_len(n, f);
	count = count_hex_total(n, upper, f, len);
	return (count);
}
