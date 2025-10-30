/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 19:56:42 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/30 17:48:17 by michel_32        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*start;
	t_list	*new;
	void	*new_content;

	if (!lst || !f || !del)
		return (NULL);
	start = NULL;
	while (lst)
	{
		new_content = (*f)(lst->cont);
		new = ft_lstnew(new_content);
		if (!new)
			return ((*del)(new_content), ft_lstclear(&start, del), NULL);
		lst = lst->next;
		ft_lstadd_back(&start, new);
	}
	return (start);
}
