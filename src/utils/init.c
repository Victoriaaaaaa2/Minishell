/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Victoria <Victoria@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 21:11:19 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/17 17:23:03 by Victoria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	init_data(t_data *data)
{
	char	*pwd;

	ft_bzero(data, sizeof(t_data));
	pwd = getenv("PWD");
	data->pwd = ft_strdup(pwd);
	if (!data->pwd)
		ft_exit_msh(EXIT_FAILURE, "data->pwd malloc error", data);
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

t_env	*init_the_env(char *envp, t_data *data)
{
	t_env	*env;

	env = (t_env *)malloc(sizeof(t_env));
	if (!env)
		ft_exit_msh(EXIT_FAILURE, "env malloc error", data);
	env->key = ft_substr(envp, 0, key_len(envp));
	if (!env->key)
	{
		ft_free_env(env);
		ft_exit_msh(EXIT_FAILURE, "env->key malloc error", data);
	}
	if (!ft_strcmp(env->key, "OLDPWD"))
		env->value = NULL;
	else
	{
		env->value = ft_strdup(getenv(env->key));
		if (!env->value)
			ft_exit_msh(EXIT_FAILURE, "env->value malloc error", data);
	}
	return (env);
}

void	init_envp_list(char **envp, t_data *data)
{
	int		i;
	t_env	*env;
	t_list	*new;

	i = 0;
	while (envp[i])
	{
		env = init_the_env(envp[i], data);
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
