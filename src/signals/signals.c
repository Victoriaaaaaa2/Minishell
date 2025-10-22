/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 10:45:16 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/22 19:25:59 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void    ft_handle_sigint()
{
	int	saved_errno; //protection in case a function modifies errno inside the
	//signal handler

	saved_errno = errno;
	g_sig_flag = SIGINT;
	// write(1, "\n", 1);
	rl_done = 1;
	// write(1, "SIGINT catched !\n", 17);
	//use the readline lib functions to replace and  create a new line
	errno = saved_errno;
}

// struct sigaction    ft_init_sa_struct()
// {
// 	struct sigaction sa_struct;

//     sa_struct.sa_handler = ft_handle_signal;
//     sigemptyset(&sa_struct.sa_mask);
//     sa_struct.sa_flags = 0;
//     sigaction(SIGINT, &sa_struct, NULL);
//     sigaction(SIGQUIT, &sa_struct, NULL);
// }

void	ft_set_parent_signals()
{
	signal(SIGINT, ft_handle_sigint); // Ctrl + C
	signal(SIGQUIT, SIG_IGN); // Ctrl + backslash
	rl_catch_signals = 0;
	rl_catch_sigwinch = 1;
}

void	ft_set_child_signals()
{
	signal(SIGINT, SIG_DFL); // or not ?
	signal(SIGQUIT, SIG_DFL);
}
