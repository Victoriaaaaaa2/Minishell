/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_expander.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 20:23:16 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/21 15:57:05 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// static size_t	word_count(char const *s)
// {
// 	size_t	i;

// 	i = 0;
// 	while (*s && ft_isspace(*s))
// 		s++;
// 	while (*s)
// 	{
// 		if (!ft_isspace(*s) && (ft_isspace(*(s + 1)) || !*(s + 1)))
// 			i++;
// 		s++;
// 	}
// 	return (i);
// }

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

// static char	**ft_free(char **a, int i)
// {
// 	while (i >= 0)
// 	{
// 		free(a[i]);
// 		i--;
// 	}
// 	free(a);
// 	return (NULL);
// }

t_list	*ft_split_expander(char const *s, t_data *data)
{
	t_list	*head;
	t_list	*new;
	char	*content;

	head = NULL;
	while (*s)
	{
		while (ft_isspace(*s))
			s++;
		if (*s)
		{
			content = ft_dup(s);
			if (!content)
			{
				ft_lstclear(&head, free);
				ft_exit_msh(1, "ft_split_expander: malloc failed", data);
			}
			new = ft_lstnew(content);
			if (!new)
			{
				ft_lstclear(&head, free);
				free(content);
				ft_exit_msh(1, "ft_split_expander: malloc failed", data);
			}
			ft_lstadd_back(&head, new);
		}
		while (*s && !ft_isspace(*s))
			s++;
	}
	return (head);
}
