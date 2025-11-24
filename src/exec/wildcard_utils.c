/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 19:18:43 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/24 21:02:40 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_swap(void **a, void **b)
{
	void	*temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	ft_list_sort(t_list **begin_list, int (*cmp)())
{
	t_list	*list_ptr;
	t_list	*list_other_ptr;
	int		i;
	int		j;
	int		size;

	size = ft_lstsize(*begin_list);
	i = 0;
	list_ptr = *begin_list;
	while (i < size - 1)
	{
		j = 0;
		list_other_ptr = list_ptr->next;
		while (j < size - i - 1)
		{
			if ((*cmp)(list_ptr->cont, list_other_ptr->cont) > 0)
				ft_swap(&list_ptr->cont, &list_other_ptr->cont);
			list_other_ptr = list_other_ptr->next;
			j++;
		}
		list_ptr = list_ptr->next;
		i++;
	}
}

int	ft_cmp(void *a, void *b)
{
	return (ft_strcmp((char *)a, (char *)b));
}
