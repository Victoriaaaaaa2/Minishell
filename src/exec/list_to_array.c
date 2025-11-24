/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_to_array.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Victoria <Victoria@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 17:12:47 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/15 18:04:57 by Victoria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*envp_join(t_list *current, t_data *data, char **envp)
{
	char	*key;
	char	*value;
	char	*res;
	char	*tmp;

	key = ((t_env *)(current->cont))->key;
	value = ((t_env *)(current->cont))->value;
	if (!value)
	{
		tmp = ft_strdup(key);
		if (!tmp)
			ft_exit_msh(EXIT_FAILURE, "malloc error in envp_join", data);
		return (tmp);
	}
	tmp = ft_strjoin(key, "=");
	if (!tmp)
		ft_exit_msh(EXIT_FAILURE, "malloc error in envp_join", data);
	res = ft_strjoin(tmp, value);
	if (!res)
	{
		free(tmp);
		free_split(envp);
		ft_exit_msh(EXIT_FAILURE, "malloc error in envp_join", data);
	}
	free(tmp);
	return (res);
}

char	**ft_list_to_array(t_list *envp_list, t_data *data)
{
	char	**envp;
	int		i;
	int		size;
	t_list	*current;

	i = 0;
	size = ft_lstsize(envp_list);
	current = envp_list;
	envp = (char **)malloc(sizeof(char *) * (size + 1));
	if (!envp)
		ft_exit_msh(EXIT_FAILURE, "list_to_array malloc error", data);
	while (current)
	{
		envp[i] = envp_join(current, data, envp);
		i++;
		current = current->next;
	}
	envp[i] = NULL;
	return (envp);
}
