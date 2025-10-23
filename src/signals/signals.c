/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 10:45:16 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/23 18:11:45 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
/*
* displays a new line if SIGINT catched. saved_errno: protection in case a
* function modifies errno inside the signal handler
*/
void	ft_sigint_main_process(int sig)
{
	int	saved_errno;

	(void)sig;
	saved_errno = errno;
	write(STDERR_FILENO, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	errno = saved_errno;
}

/*
* only prints a \n. Handler used for parent process when one or more childs are
forked.
*/
void	ft_sigint_parent(int sig)
{
	int	saved_errno;

	(void)sig;
	saved_errno = errno;
	write(2, "\n", 1);
	errno = saved_errno;
}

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
