/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 17:15:26 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/26 17:16:28 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_lstclear_part(t_list **part_begin)
{
	t_list	*next;

	if (!(*part_begin))
		return ;
	while (*part_begin)
	{
		next = (*part_begin)->next;
		if (((t_part *)((*part_begin)->cont))->str)
			free(((t_part *)((*part_begin)->cont))->str);
		free((*part_begin)->cont);
		free(*part_begin);
		*part_begin = next;
	}
	*part_begin = NULL;
}

void	ft_free_token(void *cont)
{
	if (!cont)
		return ;
	if (((t_tkn *)(cont))->name)
		free(((t_tkn *)(cont))->name);
	free(cont);
}

void	ft_free_env(void *cont)
{
	if (!cont)
		return ;
	if (((t_env *)cont)->key)
		free(((t_env *)cont)->key);
	if (((t_env *)cont)->value)
		free(((t_env *)cont)->value);
	free(cont);
}

void	free_split(char **cmd_args)
{
	int	i;

	i = 0;
	if (!cmd_args)
		return ;
	while (cmd_args && cmd_args[i])
	{
		free(cmd_args[i]);
		i++;
	}
	free(cmd_args);
}

void	ft_free_redir(t_redir *r)
{
	if (r->hdoc_fd != -1)
		close(r->hdoc_fd);
	if (r->target)
		free(r->target);
	free(r);
}
