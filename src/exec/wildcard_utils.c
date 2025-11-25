/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 19:18:43 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/25 14:46:44 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	check_order(t_list* lst, int (*cmp)(void *, void *))
{
	while (lst && lst->next)
	{
		if ((*cmp)(lst->cont, lst->next->cont))
			lst = lst->next;
		else
			return (0);
	}
	return (1);
}

t_list	*sort_list(t_list* lst, int (*cmp)(void *, void *))
{
	void	*i;
	t_list	*temp;

	while (!check_order(lst, cmp))
	{
		temp = lst;
		while (temp && temp->next)
		{
			if ((*cmp)(temp->cont, temp->next->cont))
				temp = temp->next;
			else
			{
				i = temp->cont;
				temp->cont = temp->next->cont;
				temp->next->cont = i;
				temp = lst->next;
			}
		}
	}
	return (lst);
}

int	ft_cmp(void *a, void *b)
{
	return (ft_strcmp((char *)a, (char *)b) <= 0);
}
