/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_str.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 12:39:17 by zhwu              #+#    #+#             */
/*   Updated: 2025/08/05 21:01:32 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

int	print_str(char *s, t_format f)
{
	int	len;
	int	count;

	count = 0;
	if (!s && f.precision > 0 && f.precision < 6)
	{
		count += print_padding(f.width, ' ');
		return (count);
	}
	if (!s)
		s = "(null)";
	len = 0;
	count = 0;
	while (s[len] && (!f.precision_set || len < f.precision))
		len++;
	if (!f.left_justify)
		count += print_padding(f.width - len, ' ');
	count += write(1, s, len);
	if (f.left_justify)
		count += print_padding(f.width - len, ' ');
	return (count);
}
