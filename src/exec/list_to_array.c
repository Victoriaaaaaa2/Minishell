/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_to_array.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: michel_32 <michel_32@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 17:12:47 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/30 17:48:17 by michel_32        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*envp_join(t_list *current, t_data *data)
{
	char	*key;
	char	*value;
	char	*res;
	char	*tmp;

	key = ((t_env *)(current->cont))->key;
	value = ((t_env *)(current->cont))->value;
	tmp = ft_strjoin(key, "=");
	if (!tmp)
		error_exit(EXIT_FAILURE, "malloc error in envp_join", data);
	res = ft_strjoin(tmp, value);
	free(tmp);
	if (!res)
		error_exit(EXIT_FAILURE, "malloc error in envp_join", data);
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
		error_exit(EXIT_FAILURE, "list_to_array malloc error", data);
	while (current)
	{
		envp[i] = envp_join(current, data);
		i++;
		current = current->next;
	}
	envp[i] = NULL;
	return (envp);
}
