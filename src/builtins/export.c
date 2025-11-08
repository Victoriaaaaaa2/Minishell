/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 14:06:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/08 21:29:29 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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

int	update_env(t_data *data, char *key, char *value, char *argv)
{
	t_list	*current;
	char	*temp;

	while (*argv && *argv != '=' && *argv != '+')
		argv++;
	current = data->envp_list;
	while (current)
	{
		if (!ft_strncmp(key, ((t_env *)(current->cont))->key, ft_strlen(key) + 1))
		{
			if (*argv == '+')
			{
				temp = ft_strjoin(((t_env *)(current->cont))->value, value);
				if (!temp)
					ft_exit_msh(EXIT_FAILURE, "update_env: temp malloc error", data);
				free(((t_env *)(current->cont))->value);
				free(value);
				((t_env *)(current->cont))->value = temp;
			}
			else
			{
				free(((t_env *)(current->cont))->value);
				((t_env *)(current->cont))->value = value;
			}
			free(key);
			return (1);
		}
		current = current->next;
	}
	return (0);
}

void	add_env(t_list **envp_list, char *key, char *value, t_data *data)
{
	t_env	*env;
	t_list	*new;

	env = (t_env *)malloc(sizeof(t_env));
	if (!env)
	{
		free(key);
		free(value);
		ft_exit_msh(EXIT_FAILURE, "malloc error in export", data);
	}
	env->key = key;
	env->value = value;
	new = ft_lstnew(env);
	if (!new)
	{
		ft_free_env(env);
		ft_exit_msh(EXIT_FAILURE, "env new malloc error", data);
	}
	ft_lstadd_front(envp_list, new);
}

int	ft_export_builtin(char **argv, t_data *data)
{
	int		i;
	char	*key;
	char	*value;

	if (!argv[1])
		return (print_sorted_env(data->envp_list));
	i = 1;
	while (argv[i])
	{
		if (!is_valid_identifier(argv[i]))
		{
			ft_putstr_fd("minishell: export: `", 2);
			ft_putstr_fd(argv[i], 2);
			ft_putendl_fd("': not a valid identifier", 2);
			return (1);
		}
		key = get_key(argv[i], data);
		value = get_value(argv[i], data);
		if (!update_env(data, key, value, argv[i]))
			add_env(&data->envp_list, key, value, data);
		i++;
	}
	return (0);
}
