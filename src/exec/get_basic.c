/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_basic.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/23 20:05:27 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/25 20:57:00 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// void	before_dollar(t_list **res, int start, char *to_expand, t_data *data)
// {
// 	char	*content;
// 	t_list	*new;

// 	if (start < data->cur) //saving chars before the '$'
// 	{
// 		content = ft_substr(to_expand, start, data->cur - start);
// 		if (!content)
// 		{
// 			ft_lstclear(res, free);
// 			ft_exit_msh(1, "get_basic: malloc failed", data);
// 		}
// 		new = lstnew_and_check(content, "get_basic: malloc failed", data);
// 		ft_lstadd_back(res, new);
// 	}
// }

// void	after_dollar(t_list *dollar, int start, char *to_expand, t_data *data)
// {
// 	char	*content;
// 	t_list	*new;

// 	content = ft_substr(to_expand, start, data->cur - start);
// 	if (!content)
// 	{
// 		ft_lstclear(res, free);
// 		ft_exit_msh(1, "get_basic: malloc failed", data);
// 	}
// 	new = lstnew_and_check(content, "get_basic: malloc failed", data); //saving chars after the '$[valid or invalid name]'
// 	ft_lstadd_back(res, new);
// }

t_list	*get_basic(char *to_expand, t_data *data)
{
	t_list	*res;
	char	*basic;

	res = NULL;
	basic = get_basic_string(to_expand, data);
	if (basic && basic != (char *)1)
		res = ft_split_expander(basic, data); //saving chars after the '$[valid or invalid name]'
	free(basic);
	// ft_wildcard(&res, data);
	return (res);
}
