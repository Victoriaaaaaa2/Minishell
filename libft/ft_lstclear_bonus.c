/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 19:15:30 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/30 17:48:17 by michel_32        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*next;

	if (!(*lst))
		return ;
	while (*lst)
	{
		next = (*lst)->next;
		(*del)((*lst)->cont);
		free(*lst);
		*lst = next;
	}
	*lst = NULL;
}
