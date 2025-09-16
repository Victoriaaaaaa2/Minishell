/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_char.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 12:34:08 by zhwu              #+#    #+#             */
/*   Updated: 2025/08/05 21:01:07 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	print_char(char c, t_format f)
{
	int	count;
	int	pad;

	count = 0;
	if (f.width > 1)
		pad = f.width - 1;
	else
		pad = 0;
	if (!f.left_justify)
	{
		if (f.zero_padding)
			count += print_padding(pad, '0');
		else
			count += print_padding(pad, ' ');
	}
	count += write(1, &c, 1);
	if (f.left_justify)
		count += print_padding(pad, ' ');
	return (count);
}
/*
int	main()
{
	ft_printf("age: %09c\n", 'a');
	return (0);
}*/
