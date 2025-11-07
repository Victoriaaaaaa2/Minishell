/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 21:11:19 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/07 14:23:08 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	init_data(t_data *data)
{
	ft_bzero(data, sizeof(t_data));
}

int	key_len(char *v)
{
	int	i;

	i = 0;
	while (v[i] && v[i] != '=')
		i++;
	return (i);
}

int	value_len(char *v)
{
	int	i;

	i = ft_strlen(v) - key_len(v) - 1;
	return (i);
}

void	init_envp_list(char **envp, t_data *data)
{
	int		i;
	char	*value;
	t_env	*env;
	t_list	*new;

	i = 0;
	while (envp[i])
	{
		env = (t_env *)malloc(sizeof(t_env));
		if (!env)
			ft_exit_msh(EXIT_FAILURE, "env malloc error", data);
		env->key = ft_substr(envp[i], 0, key_len(envp[i]));
		if (!env->key)
		{
			ft_free_env(env);
			ft_exit_msh(EXIT_FAILURE, "env->key malloc error", data);
		}
		value = getenv(env->key);
		env->value = ft_strdup(value);
		if (!env->value)
		{
			ft_free_env(env);
			ft_exit_msh(EXIT_FAILURE, "env->value malloc error", data);
		}
		new = ft_lstnew(env);
		if (!new)
		{
			ft_free_env(env);
			ft_exit_msh(EXIT_FAILURE, "new malloc error", data);
		}
		ft_lstadd_back(&data->envp_list, new);
		i++;
	}
}

