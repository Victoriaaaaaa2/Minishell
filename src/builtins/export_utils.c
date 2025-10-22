/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 14:15:20 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/22 21:14:24 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_swap(void *a, void *b)
{
	void	*temp;

	temp = a;
	a = b;
	b = temp;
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
		j = i;
		list_other_ptr = list_ptr->next;
		while (j < size - 1)
		{
			if ((*cmp)(list_ptr->content, list_other_ptr->content) > 0)
				ft_swap(list_ptr->content, list_other_ptr->content);
			j++;
		}
		i++;
	}
}

int	ft_cmp(void *a, void *b)
{
	char	*key;
	char	*value;

	key = ((t_env *)a)->key;
	value = ((t_env *)b)->value;
	return (ft_strncmp(key, value, ft_strlen(key) + 1));
}

int	print_sorted_env(t_list *envp_list)
{
	t_list	*current;

	// ft_list_sort(&envp_list, ft_cmp);
	current = envp_list;
	while (current)
	{
		printf("export ");
		printf("%s", ((t_env *)(current->content))->key);
		printf("=\"");
		printf("%s\"\n", ((t_env *)(current->content))->value);
		current = current->next;
	}
	return (0);
}

int	is_valid_identifier(char *s)
{
	if (!*s || (!ft_isalpha(*s) && (*s) != '_'))
		return (0);
	while (*s && *s != '=')
	{
		if(!ft_isalnum(*s) && (*s) != '_')
			return (0);
		s++;
	}
	return (1);
}
