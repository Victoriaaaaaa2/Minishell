/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 15:40:51 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/24 14:10:41 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	add_card(struct dirent *ent, t_list **head, t_data *data)
{
	char			*name;
	t_list			*new;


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

int wildcard_match(char *pattern, char *text)
{
    char *p = pattern;
    char *t = text;
    char *star = NULL;
    char *backup = NULL;

    while (*t)
	{
        if (*p == *t || *p == '?')
		{
            p++;
            t++;
        }
        else if (*p == '*')
		{
            star = p++;
            backup = t;
        }
        else if (star)
		{
            p = star + 1;
            t = ++backup;
        }
        else
            return 0;
    }
    while (*p == '*')
        p++;
    return (*p == '\0');
}

void	fill_res(t_list **res, t_list *cur_basic, t_list *cards)
{
	t_list	*cur_card;
	
	cur_card = cards;
	while (cur_card)
	{
		if (wildcard_match((char *)(cur_card->cont), (char *)(cur_basic->cont)))
			ft_lstadd_back(res, cur_card);
		cur_card = cur_card->next;
	}
}

void	replace_cur_basic(t_list *previous, t_list *res, t_list *cur_basic, t_list **basic)
{
	if (previous)
	{
		previous->next = res;
		while (res->next)
			res = res->next;
		res->next = cur_basic->next;
	}
	else
	{
		*basic = res;
		while (res->next)
			res = res->next;
		res->next = cur_basic->next;
	}
	ft_lstdelone(cur_basic, free);	
}

void	ft_wildcard(t_list **basic, t_data *data)
{
	t_list	*cards;
	t_list	*res;
	t_list	*cur_basic;
	t_list	*previous;
	t_list	*next;

	cards = collecte_cards(data);
	cur_basic = *basic;
	res = NULL;
	previous = NULL;
	while (cur_basic)
	{
		next = cur_basic->next;
		fill_res(&res, cur_basic, cards);
		if (res)
		{
			previous = res;
			while (previous->next)
				previous = previous->next;
			replace_cur_basic(previous, res, cur_basic, basic);
		}
		else
			previous = cur_basic;
		cur_basic = next;
	}
}

