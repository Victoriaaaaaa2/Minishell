/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_uint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 12:39:43 by zhwu              #+#    #+#             */
/*   Updated: 2025/08/05 21:01:38 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_unsigned_len(unsigned int n, t_format f)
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

char	*ft_utoa(unsigned int n, t_format f)
{
	char	*s;
	int		len;

	len = ft_unsigned_len(n, f);
	s = (char *)malloc(sizeof(char) * (len + 1));
	if (!s)
		return (0);
	s[len] = '\0';
	if (n == 0)
		s[0] = '0';
	while (n)
	{
		len--;
		s[len] = n % 10 + 48;
		n /= 10;
	}
	return (s);
}

int	print_uint(unsigned int n, t_format f)
{
	int		count;
	char	*buffer;
	int		len;

	count = 0;
	buffer = ft_utoa(n, f);
	if (!buffer)
		return (0);
	len = ft_unsigned_len(n, f);
	if (!f.left_justify && f.precision > len
		&& (!f.zero_padding || f.precision_set))
		count += print_padding(f.width - f.precision, ' ');
	else if (!f.left_justify && (!f.zero_padding || f.precision_set))
		count += print_padding(f.width - len, ' ');
	if (!f.left_justify && f.zero_padding && !f.precision_set)
		count += print_padding(f.width - len, '0');
	else
		count += print_padding(f.precision - len, '0');
	count += write(1, buffer, len);
	if (f.left_justify && f.precision > len)
		count += print_padding(f.width - f.precision, ' ');
	else if (f.left_justify)
		count += print_padding(f.width - len, ' ');
	return (free(buffer), count);
}
