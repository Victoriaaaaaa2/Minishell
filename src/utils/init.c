/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 21:11:19 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/20 16:52:49 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	init_data(t_data *data, char *line)
{
	data->line = line;
    data->token_begin = NULL;
    data->token = NULL;
	data->cur = 0;
	data->building_word = 0;
	data->status = 0;
	data->envp_list = NULL;
	data->part_begin = NULL;
	data->ast = NULL;
	data->pfd_list = NULL;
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
			error_exit("env malloc error", data);
		env->key = ft_substr(envp[i], 0, key_len(envp[i]));
		if (!env->key)
			error_exit("env->key malloc error", data);
		value = getenv(env->key);
		env->value = ft_strdup(value);
		if (!env->value)
			error_exit("env->value malloc error", data);
		new = ft_lstnew(env);
		if (!new)
			error_exit("new malloc error", data);
		ft_lstadd_back(&data->envp_list, new);
		i++;
	}
}

