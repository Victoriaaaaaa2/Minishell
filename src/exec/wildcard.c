/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 15:40:51 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/24 19:09:33 by zhwu             ###   ########.fr       */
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
	head = NULL;
	while (ent)
	{
		add_card(ent, &head, data);
		ent = readdir(dir);
	}
	closedir(dir);
	return (head);
}

int wildcard_match(char *t, char *p)
{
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

void	fill_res(t_list **res, t_list *cur_basic, t_list *cards, t_data *data)
{
	t_list	*cur_card;
	t_list	*new;

	cur_card = cards;
	while (cur_card)
	{
		if (wildcard_match((char *)(cur_card->cont), (char *)(cur_basic->cont)))
		{
			new = dup_lstnew_check((char *)(cur_card->cont), "fill_res: malloc failed", data);
			ft_lstadd_back(res, new);
		}
		cur_card = cur_card->next;
	}
}

void	replace_cur_basic(t_list *previous, t_list *res, t_list *cur_basic, t_list **basic)
{
	t_list	*tail;
	t_list	*next;

	tail = res;
	next = cur_basic->next;
	while (tail->next)
		tail = tail->next;
	if (previous)
		previous->next = res;
	else
		*basic = res;
	tail->next = next;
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
	previous = NULL;
	while (cur_basic)
	{
		next = cur_basic->next;
		res = NULL;
		fill_res(&res, cur_basic, cards, data);
		if (res)
		{
			replace_cur_basic(previous, res, cur_basic, basic);
			while (res->next)
				res = res->next;
			previous = res;
		}
		else
			previous = cur_basic;
		cur_basic = next;
	}
	ft_lstclear(&cards, free);
}

