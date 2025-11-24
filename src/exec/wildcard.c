/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 15:40:51 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/23 20:37:42 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	add_card(struct dirent *ent, t_list **head, t_data *data)
{
	char			*name;
	t_list			*new;

	if (ent->d_name)
	{
		name = ft_strdup(ent->d_name);
		if (!name)
		{
			ft_lstclear(head, free);
			ft_exit_msh(1, "ft_wildcard: malloc failed", data);
		}
		new = ft_lstnew(name);
		if (!new)
		{
			free(name);
			ft_lstclear(head, free);
			ft_exit_msh(1, "ft_wildcard: malloc failed", data);
		}
		ft_lstadd_back(head, new);
	}
}

t_list	*collecte_cards(t_data *data)
{
	DIR				*dir;
	struct dirent	*ent;
	t_list			*head;

	dir = opendir(".");
	ent = readdir(dir);
	while (ent)
	{
		add_card(ent, &head, data);
		ent = readdir(dir);
	}
	closedir(dir);
	return (head);
}

void	match_before(char *s, t_list **head)
{
	t_list	*previous;
	t_list	*current;

	previous = NULL;
	current = *head;
	while (current)
	{
		if (ft_strncmp(s, (char *)(current->cont), ft_strlen(s)))
		{
			if (previous)
				previous->next = current->next;
			else
				*head = current->next;
			ft_lstdelone(current, free);
		}
		previous = current;
		current = current->next;
	}
}
