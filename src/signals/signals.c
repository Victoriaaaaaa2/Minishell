/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 10:45:16 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/23 12:09:14 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
/*
* displays a new line if SIGINT catched. saved_errno: protection in case a
* function modifies errno inside the signal handler
*/
void	ft_handle_sigint(int sig)
{
	int	saved_errno;

	(void)sig;
	saved_errno = errno;
	write(2, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	errno = saved_errno;
}

/*
* only prints a \n. Handler used for parent process when one or more childs are
forked.
*/
void	ft_sigint_with_childs(int sig)
{
	int	saved_errno;

	(void)sig;
	saved_errno = errno;
	write(2, "\n", 1);
	errno = saved_errno;
}

void	ft_set_parent_signals()
{
	signal(SIGINT, ft_handle_sigint);
	signal(SIGQUIT, SIG_IGN);
}

void	ft_set_child_signals()
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}
