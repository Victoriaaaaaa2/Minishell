/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 14:15:20 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/25 20:12:02 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// void	ft_swap(void **a, void **b)
// {
// 	void	*temp;

// 	temp = *a;
// 	*a = *b;
// 	*b = temp;
// }

// void	ft_list_sort(t_list **begin_list, int (*cmp)())
// {
// 	t_list	*list_ptr;
// 	t_list	*list_other_ptr;

// 	list_ptr = *begin_list;
// 	while (list_ptr->next)
// 	{
// 		list_other_ptr = list_ptr->next;
// 		while (list_other_ptr)
// 		{
// 			if ((*cmp)(list_ptr->content, list_other_ptr->content) > 0)
// 				ft_swap(list_ptr->content, list_other_ptr->content);
// 			list_other_ptr = list_other_ptr->next;
// 		}
// 		list_ptr = list_ptr->next;
// 	}
// }

// void	print_sorted_env_inner(t_list **begin_list, int (*cmp)())
// {
// 	t_list	*smallest;
// 	t_list	*last_printed;
// 	t_list	*current;
// 	int		size;

// 	size = ft_lstsize(*begin_list);
// 	last_printed = NULL;
// 	smallest = *begin_list;
// 	while (size--)
// 	{
// 		current = *begin_list;
// 		while (current)
// 		{
// 			// skip the nodes smaller than the last_printed
// 			// if last_printed == NULL -> nothing was printed yet (so we will always try to update smallest)
// 			if (last_printed != NULL && (*cmp)(current->content, last_printed->content) <= 0)
// 			{
// 				current = current->next;
// 				continue;
// 			}
// 			// check if current is smaller than the current smallest
// 			// last_printed == smallest -> first 'valid' env

// 			// if current is the smallest non-printed env
// 			if (smallest == last_printed)
// 				smallest = current;
// 			// if current is smaller than current smallest
// 			else if ((*cmp)(current->content, smallest->content) < 0)
// 				smallest = current;
				
// 			current = current->next;
// 		}
// 		printf("export %s", ((t_env *)smallest->content)->key);
// 		printf("=%s\n", ((t_env *)smallest->content)->value);
// 		last_printed = smallest;
// 	}
// }

void	print_sorted_env_inner(t_list **begin_list, int (*cmp)())
{
	t_list	*save;
	t_list	*last_printed;
	t_list	*current;
	int		size;

	size = ft_lstsize(*begin_list);
	last_printed = NULL;
	save = *begin_list;
	while (size--)
	{
		current = *begin_list;
		while (current)
		{
			// skip the nodes that we will never pass to save : those smaller than the last_printed
			// if last_printed == NULL -> nothing was printed yet (so we will always try to update save)
			if (last_printed != NULL && (*cmp)(current->content, last_printed->content) <= 0)
			{
				current = current->next;
				continue;
			}

			// check if current is smaller than save
			// last_printed == save -> save is not updated yet, we can update it for the first time
			if (save == last_printed || (*cmp)(current->content, save->content) < 0)
				save = current;
				
			current = current->next;
		}
		printf("export %s", ((t_env *)save->content)->key);
		printf("=%s\n", ((t_env *)save->content)->value);
		last_printed = save;
	}
}
// void	print_sorted_env_inner(t_list **begin_list, int (*cmp)())
// {
// 	t_list	*save;
// 	t_list	*print;
// 	t_list	*current;
// 	int		size;

// 	size = ft_lstsize(*begin_list);
// 	print = NULL;
// 	save = *begin_list;
// 	while (size--)
// 	{
// 		current = *begin_list;
// 		while (current)
// 		{
// 			if ((!print || (*cmp)(current->content, print->content) > 0)
// 				&& (save == print || ((*cmp)(current->content, save->content)) < 0))
// 					save = current;
// 			current = current->next;
// 		}
// 		print = save;
// 		printf("export %s", ((t_env *)print->content)->key);
// 		printf("=%s\n", ((t_env *)print->content)->value);
// 	}
// }

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s2)
	{
		if (*s1 != *s2)
			return (*(unsigned char *)s1 - *(unsigned char *)s2);
		s1++;
		s2++;
	}
	return (*(unsigned char *)s1 - *(unsigned char *)s2);
}

int	ft_cmp(void *a, void *b)
{
	char	*key_a;
	char	*key_b;

	key_a = ((t_env *)a)->key;
	key_b = ((t_env *)b)->key;
	return (ft_strcmp(key_a, key_b));
}

int	print_sorted_env(t_list *envp_list)
{
	if (!envp_list)
		return (0);
	print_sorted_env_inner(&envp_list, ft_cmp);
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
