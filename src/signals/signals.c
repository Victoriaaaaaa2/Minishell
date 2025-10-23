/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 10:45:16 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/23 12:03:03 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void    ft_handle_sigint(int sig)
{
	int	saved_errno; //protection in case a function modifies errno inside the
	//signal handler

	(void)sig;
	saved_errno = errno;
	// g_sig_flag = SIGINT;
	write(2, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	// rl_done = 1;
	// write(1, "SIGINT catched !\n", 17);
	errno = saved_errno;
}

void    ft_sigint_with_childs(int sig)
{
	int	saved_errno; //protection in case a function modifies errno inside the
	//signal handler

	(void)sig;
	saved_errno = errno;
	write(2, "\n", 1);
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
	// rl_catch_signals = 0;
	// rl_catch_sigwinch = 1;
}

void	ft_set_child_signals()
{
	signal(SIGINT, SIG_DFL); // or not ?
	// signal(SIGINT, ft_handle_sigint); // Ctrl + C
	signal(SIGQUIT, SIG_DFL);
}
