/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 14:06:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/10 13:29:40 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_key(char *s, t_data *data)
{
	char	*key;
	
	key = ft_substr(s, 0, key_len(s));
	if (!key)
		error_exit("malloc error key\n", data);
		return (key);
}

char	*get_value(char *s, t_data *data)
{
	char	*value;
	
	value = ft_substr(s, key_len(s) + 1, value_len(s));
	if (!value)
		error_exit("malloc error value\n", data);
	return (value);
}

int	update_env(t_list *envp_list, char *key, char *value)
{
	t_list	*current;
	t_env	*env;
	int		updated;
	
	current = envp_list;
	updated = 0;
	while (current)
	{
		if (!ft_strncmp(key, ((t_env *)(current->content))->key, ft_strlen(key) + 1))
		{
			free(((t_env *)(current->content))->value);
			((t_env *)(current->content))->value = value;
			updated = 1;
		}
		current = current->next;
	}
	return (updated);
}

void	add_env(t_list *envp_list, char *key, char *value, t_data *data)
{
	t_env	*env;
	t_list	*new;
	
	env = (t_env *)malloc(sizeof(t_env));
	if (!env)
		error_exit("malloc error in export\n", data);
	env->key = key;
	env->value = value;
	new = ft_lstnew(env);
	if (!new)
		error_exit("env new malloc error\n", data);
	ft_lstadd_back(&envp_list, new);
}

int	ft_export(char **argv, t_list *envp_list, t_data *data)
{
	int		i;
	char	*key;
	char	*value;

	ft_list_sort(&envp_list, &ft_cmp);
	if (!argv[1])
		return (print_sorted_env(envp_list));
	i = 1;
	while (argv[i])
	{
		if (!is_valid_identifier(argv[i]))
		{
			ft_putstr_fd("minishell: export: ", 2);
			ft_putstr_fd(argv[i], 2);
			error_exit(": not a valid identifier\n", data);
		}
		key = get_key(argv[i], data);
		value = get_value(argv[i], data);
		if (!update_env(envp_list, key, value))
			add_env(envp_list, key, value, data);
		i++;
	}
	return (0);
}
