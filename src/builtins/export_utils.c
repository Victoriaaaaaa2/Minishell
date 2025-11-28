/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 14:15:20 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/26 17:30:14 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// int	ft_cmp(void *a, void *b)
// {
// 	char	*key_a;
// 	char	*key_b;

// 	key_a = ((t_env *)a)->key;
// 	key_b = ((t_env *)b)->key;
// 	return (ft_strcmp(key_a, key_b));
// }

// int	print_sorted_env(t_list *envp_list)
// {
// 	t_list	*save;
// 	t_list	*last;
// 	t_list	*current;
// 	int		size;

// 	if (!envp_list)
// 		return (0);
// 	size = ft_lstsize(envp_list);
// 	last = NULL;
// 	while (size--)
// 	{
// 		save = NULL;
// 		current = envp_list;
// 		while (current)
// 		{
// 			if ((!save || ft_cmp(current->cont, save->cont) < 0)
// 				&& (!last || ft_cmp(current->cont, last->cont) > 0))
// 				save = current;
// 			current = current->next;
// 		}
// 		printf("export %s", ((t_env *)save->cont)->key);
// 		if (((t_env *)save->cont)->value)
// 			printf("=\"%s\"\n", ((t_env *)save->cont)->value);
// 		else
// 			printf("\n");
// 		last = save;
// 	}
// 	return (0);
// }

int	print_sorted_env(t_list *envp_list)
{
	if (!envp_list)
		return (0);
	while (envp_list)
	{
		printf("export %s", ((t_env *)envp_list->cont)->key);
		if (((t_env *)envp_list->cont)->value)
			printf("=\"%s\"\n", ((t_env *)envp_list->cont)->value);
		else
			printf("\n");
		envp_list = envp_list->next;
	}
	return (0);
}

int	is_valid_identifier(char *s)
{
	if (!*s || (!ft_isalpha(*s) && (*s) != '_'))
		return (0);
	while (*s && *s != '=' && *s != '+')
	{
		if (!ft_isalnum(*s) && (*s) != '_')
			return (0);
		s++;
	}
	if (*s == '+' && *(s + 1) != '=')
		return (0);
	return (1);
}

char	*get_key(char *s, t_data *data)
{
	char	*key;
	int		i;

	i = 0;
	while (s[i] && s[i] != '+' && s[i] != '=')
		i++;
	key = ft_substr(s, 0, i);
	if (!key)
		ft_exit_msh(EXIT_FAILURE, "malloc error key", data);
	return (key);
}

char	*get_value(char *s, t_data *data)
{
	char	*value;
	int		i;

	i = 0;
	while (s[i] && s[i] != '+' && s[i] != '=')
		i++;
	if (!s[i])
		return (NULL);
	else
	{
		if (s[i] == '+')
			value = ft_substr(s, i + 2, value_len(s));
		else
			value = ft_substr(s, i + 1, value_len(s));
		if (!value)
			ft_exit_msh(EXIT_FAILURE, "malloc error value", data);
		return (value);
	}
}
