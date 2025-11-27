/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 17:15:26 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/27 10:36:33 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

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
