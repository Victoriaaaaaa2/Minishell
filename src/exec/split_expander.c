/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_expander.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 20:23:16 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/24 16:19:29 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	strlength(char const *s)
{
	int	i;

	i = 0;
	while (!ft_isspace(*s) && *s)
	{
		i++;
		s++;
	}
	return (i);
}

static char	*ft_dup(char const *s)
{
	size_t	i;
	char	*str;

	str = (char *)malloc(sizeof(char) * (strlength(s) + 1));
	if (!str)
		return (NULL);
	i = 0;
	while (!ft_isspace(*s) && *s)
	{
		str[i] = *s;
		s++;
		i++;
	}
	str[i] = '\0';
	return (str);
}

static void	lstnew_lstaddback(t_list **head, char *s, t_data *data)
{
	char	*content;
	t_list	*new;
	// t_list	*cards;

	content = ft_dup(s);
	// ft_wildcard(s);
	if (!content)
	{
		ft_lstclear(head, free);
		ft_exit_msh(1, "ft_split_expander: malloc failed", data);
	}
	new = ft_lstnew(content);
	if (!new)
	{
		ft_lstclear(head, free);
		free(content);
		ft_exit_msh(1, "ft_split_expander: malloc failed", data);
	}
	ft_lstadd_back(head, new);	
}


t_list	*ft_split_expander(char *s, t_data *data)
{
	t_list	*head;

	head = NULL;
	while (*s)
	{
		while (ft_isspace(*s))
			s++;
		if (*s)
			lstnew_lstaddback(&head, s, data);
		while (*s && !ft_isspace(*s))
			s++;
	}
	return (head);
}
