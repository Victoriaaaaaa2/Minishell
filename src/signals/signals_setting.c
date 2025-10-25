/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_setting.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 12:10:43 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/25 19:59:29 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int sig_event() {
	return (EXIT_SUCCESS);
}



/*
* setting signals disposition when the main process becomes a happy parent
*/
void	ft_setsig_parent()
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}

void	ft_setsig_main_process()
{
	struct sigaction	sa;

	rl_event_hook = sig_event;
	ft_memset(&sa, 0, sizeof(sa));
	sa.sa_handler = ft_sigint_main_process;
	sa.sa_flags = SA_RESTART;
	sigaction(SIGINT, &sa, NULL);
	signal(SIGQUIT, SIG_IGN);
	signal(SIGTSTP, SIG_IGN);
}

void	ft_setsig_child()
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

// void	ft_setsig_hdoc_parent()
// {
// 	signal(SIGINT, ft_sigint_hdoc_parent);
// 	signal(SIGQUIT, SIG_IGN);
// }

// void	ft_setsig_hdoc_child()
// {
// 	signal(SIGINT, ft_sigint_hdoc_child);
// 	signal(SIGQUIT, SIG_IGN);
// }
