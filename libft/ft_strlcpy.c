/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 17:15:15 by zhwu              #+#    #+#             */
/*   Updated: 2025/08/05 21:00:03 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t siz)
{
	size_t	srclen;
	size_t	copylen;

	srclen = ft_strlen(src);
	if (siz > 0)
	{
		if (srclen >= siz)
			copylen = siz - 1;
		else
			copylen = srclen;
		ft_memcpy(dst, src, copylen);
		dst[copylen] = '\0';
	}
	return (srclen);
}
