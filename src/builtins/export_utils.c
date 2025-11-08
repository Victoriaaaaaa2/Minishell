/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 14:15:20 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/08 21:32:59 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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
			if (last_printed != NULL && (*cmp)(current->cont, last_printed->cont) <= 0)
			{
				current = current->next;
				continue;
			}

			// check if current is smaller than save
			// last_printed == save -> save is not updated yet, we can update it for the first time
			if (save == last_printed || (*cmp)(current->cont, save->cont) < 0)
				save = current;
				
			current = current->next;
		}
		printf("export %s", ((t_env *)save->cont)->key);
		if (((t_env *)save->cont)->value)
			printf("=\"%s\"\n", ((t_env *)save->cont)->value);
		else
			printf("\n");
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
// 			if ((!print || (*cmp)(current->cont, print->cont) > 0)
// 				&& (save == print || ((*cmp)(current->cont, save->cont)) < 0))
// 					save = current;
// 			current = current->next;
// 		}
// 		print = save;
// 		printf("export %s", ((t_env *)print->cont)->key);
// 		printf("=%s\n", ((t_env *)print->cont)->value);
// 	}
// }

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
	while (*s && *s != '=' && *s != '+')
	{
		if(!ft_isalnum(*s) && (*s) != '_')
			return (0);
		s++;
	}
	if (*s == '+' && *(s + 1) != '=')
		return (0);
	return (1);
}
