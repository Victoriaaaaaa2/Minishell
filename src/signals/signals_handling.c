/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_handling.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 10:45:16 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/25 19:59:45 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
/*
* displays a new line if SIGINT catched. saved_errno: protection in case a
* function modifies errno inside the signal handler
*/
void	ft_sigint_main_process(int sig)
{
	rl_done = 1;
	g_sig_flag = 128 + sig;
}

/*
* only prints a \n. Handler used for parent process when one or more childs are
forked.
*/
void	ft_sigint_parent(int sig)
{
	g_sig_flag = 128 + sig;
}

/*
* prints a ^C\n. Handler used for parent process when a heredoc is active.
*/
// void	ft_sigint_hdoc_parent(int sig)
// {
// 	int	saved_errno;

// 	(void)sig;
// 	saved_errno = errno;
// 	write(1, "^C\n", 3);
// 	errno = saved_errno;
// }

/*
* prints a core dumped message. Handler used for parent process when one or
more childs are forked.
*/
void	ft_sigquit_parent(int sig)
{
	int	saved_errno;

	(void)sig;
	saved_errno = errno;
	write(STDERR_FILENO, "Quit (core dumped)\n", 19);
	errno = saved_errno;
}

// void	ft_sigint_hdoc_child(int sig)
// {
// 	int	saved_errno;

// 	saved_errno = errno;
// 	g_sig_flag = sig;
// 	close(STDIN_FILENO);
// 	errno = saved_errno;
// }
