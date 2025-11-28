/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 15:40:51 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/28 11:39:11 by zhwu             ###   ########.fr       */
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
	sort_list(head, ft_cmp);
	return (head);
}

int	match(char *card, char *p, char *star, char *backup)
{
    while (*card)
	{
        if (*p == *card)
		{
            p++;
            card++;
        }
        else if (*p == '*')
		{
            star = p;
			p++;
            backup = card;
        }
        else if (star)
		{
            p = star + 1;
			backup++;
            card = backup;
        }
        else
            return 0;
    }
    while (*p == '*')
        p++;
    return (*p == '\0');	
}

int wildcard_match(char *card, char *p)
{
    char *star = NULL;
    char *backup = NULL;

	star = NULL;
	backup = NULL;
	if (card[0] == '.' && p[0] != '.')
		return (0);
	return (match(card, p, star, backup));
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

typedef struct s_wildcard
{
	t_list	*cards;
	t_list	*res;
	t_list	*cur_basic;
	t_list	*previous;
	t_list	*next;
	t_list	*tmp;	
}	t_wildcard;

void	ft_wildcard(t_list **basic, t_data *data)
{
	t_wildcard	w;

	w.cards = collecte_cards(data);
	w.cur_basic = *basic;
	w.previous = NULL;
	while (w.cur_basic)
	{
		w.next = w.cur_basic->next;
		w.res = NULL;
		fill_res(&w.res, w.cur_basic, w.cards, data);
		if (w.res)
		{
			w.tmp = w.res;
			while (w.tmp->next)
				w.tmp = w.tmp->next;
			replace_cur_basic(w.previous, w.res, w.cur_basic, basic);
			w.previous = w.tmp;
		}
		else
			w.previous = w.cur_basic;
		w.cur_basic = w.next;
	}
	ft_lstclear(&w.cards, free);
}

void	trim_cards_with_before(t_list **cards, char *before)
{
	t_list	*previous;
	t_list	*current;
	t_list	*next;

	previous = NULL;
	current = *cards;
	while (current)
	{
		next = current->next;
		if (ft_strncmp(before, (char *)(current->cont), ft_strlen(before)))
		{
			if (previous)
				previous->next = current->next;
			else
				*cards = current->next;
			ft_lstdelone(current, free);
			current = NULL;
		}
		if (current)
			previous = current;
		current = next;
	}
}

void	trim_cards_with_after(t_list **cards, char *after)
{
	t_list	*previous;
	t_list	*current;
	t_list	*next;

	previous = NULL;
	current = *cards;
	while (current)
	{
		next = current->next;
		if (!match_after(after, (char *)(current->cont)))
		{
			if (previous)
				previous->next = current->next;
			else
				*cards = current->next;
			ft_lstdelone(current, free);
			current = NULL;
		}
		if (current)
			previous = current;
		current = next;
	}
}


t_list	*wildcard_after(char *before, char *after, t_data *data)
{
	t_list	*cards;
	t_list	*cur;
	t_list	*prev;

	prev = NULL;
	cards = collecte_cards(data);
	trim_cards_with_before(&cards, before);
	trim_cards_with_after(&cards, after);
}
