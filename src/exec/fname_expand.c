/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fname_expand.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 15:51:01 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/25 16:11:00 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*expand_fname(char *to_expand, t_data *data)
{
	char	*expanded;
	t_list	*new;
	char	*res;
	int		size;

	res = expand_string(to_expand, data);
	new = ft_split_expander(res, data);
	if (!new)
	{
		printf("Minishell: %s: ", to_expand);
		ft_exit_msh(1, "ambiguous redirect", data);
	}
	size = ft_lstsize(new);
	if (size != 1)
	{
		ft_lstclear(&new, free);
		printf("Minishell: %s: ", to_expand);
		ft_exit_msh(1, "ambiguous redirect", data);
	}
	expanded = ft_strdup((char *)(new->cont));
	if (!expanded)
	{
		ft_lstclear(&new, free);
		ft_exit_msh(1, "expand_fname: malloc failed", data);
	}
	return (expanded);
}
