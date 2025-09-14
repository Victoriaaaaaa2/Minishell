/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 19:06:45 by zhwu              #+#    #+#             */
/*   Updated: 2025/05/05 14:34:51 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstdelone(t_list *lst, void (*del)(void *))
{
	t_list	*temp;

	if (!lst)
		return ;
	else if (lst->next == NULL)
	{
		(*del)(lst->content);
		free(lst);
	}
	else
	{
		temp = lst->next;
		(*del)(lst->content);
		free(lst);
		lst = temp;
	}
}
