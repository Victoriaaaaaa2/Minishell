/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_expander.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 20:23:16 by zhwu              #+#    #+#             */
/*   Updated: 2025/12/01 11:12:37 by zhwu             ###   ########.fr       */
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

	content = ft_dup(s);
	if (!content)
	{
		ft_lstclear(head, free);
		data->malloc_failed = 1;
		return ;
	}
	new = ft_lstnew(content);
	if (!new)
	{
		ft_lstclear(head, free);
		free(content);
		data->malloc_failed = 1;
		return ;
	}
	ft_lstadd_back(head, new);
}

t_list	*ft_split_expander(char *s,  t_data *data)
{
	t_list	*head;
	char	*str;

	head = NULL;
	if (!*s)
	{
		str = ft_strdup(s);
		if (!str)
			return (data->malloc_failed = 1, NULL);
		head = ft_lstnew(str);
		if (!head)
			return (free(str), data->malloc_failed = 1, NULL);
	}
	while (*s)
	{
		while (ft_isspace(*s))
			s++;
		if (*s)
			lstnew_lstaddback(&head, s, data);
		if (data->malloc_failed)
			return (NULL);
		while (*s && !ft_isspace(*s))
			s++;
	}
	return (head);
}

void	lstclear_exit(t_list **head, t_data *data)
{
	ft_lstclear(head, free);
	ft_exit_msh(1, "expand: malloc error", data);
}
