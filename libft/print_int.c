/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_int.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 12:35:27 by zhwu              #+#    #+#             */
/*   Updated: 2025/08/05 21:01:16 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

int	count_after(t_format f, int len)
{
	int		count;

	count = 0;
	if (f.left_justify && f.precision > len)
		count += print_padding(f.width - f.precision - f.space_sign, ' ');
	else if (f.left_justify)
		count += print_padding(f.width - len - f.space_sign, ' ');
	return (count);
}

int	count_total(int n, t_format f, int len, int ulen)
{
	int		count;
	char	*buffer;

	count = 0;
	buffer = ft_uitoa(n, f);
	if (!buffer)
		return (0);
	if (!f.left_justify && f.precision > len)
		count += print_padding(f.width - f.precision - f.space_sign, ' ');
	else if (!f.left_justify && (!f.zero_padding || f.precision_set))
		count += print_padding(f.width - len - f.space_sign, ' ');
	if (f.space_sign && n >= 0)
		count += print_padding(1, ' ');
	if (n < 0)
		count += write(1, "-", 1);
	else if (f.plus_sign == 1)
		count += write(1, "+", 1);
	if (!f.left_justify && f.zero_padding && !f.precision_set)
		count += print_padding(f.width - len - f.space_sign, '0');
	else if (f.precision > len)
		count += print_padding(f.precision - len, '0');
	count += write(1, buffer, ulen);
	return (free(buffer), count + count_after(f, len));
}

int	print_int(int n, t_format f)
{
	int		count;
	int		len;
	int		ulen;

	count = 0;
	len = ft_len(n, &f);
	ulen = ft_ulen(n, f);
	count = count_total(n, f, len, ulen);
	return (count);
}
