/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_setting.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 12:10:43 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/24 18:02:34 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
* setting signals disposition when the main process becomes a happy parent
*/
void	ft_setsig_parent()
{
	signal(SIGINT, ft_sigint_parent);
	signal(SIGQUIT, ft_sigquit_parent);
}

void	ft_setsig_main_process()
{
	signal(SIGINT, ft_sigint_main_process);
	signal(SIGQUIT, SIG_IGN);
}

void	ft_setsig_child()
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

void	ft_setsig_hdoc_parent()
{
	signal(SIGINT, ft_sigint_hdoc_parent);
	signal(SIGQUIT, SIG_IGN);
}

void	ft_setsig_hdoc_child()
{
	signal(SIGINT, ft_sigint_hdoc_child);
	signal(SIGQUIT, SIG_DFL);
}
