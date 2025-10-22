/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 10:45:16 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/10/22 11:38:34 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void    ft_handle_sigint()
{
	write(1, "SIGINT catched ! Byeee", 22);
	//use the readline lib functions to replace and  create a new line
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
}

void	ft_set_child_signals()
{
	signal(SIGINT, SIG_DFL); // or not ?
	signal(SIGQUIT, SIG_DFL);
}

int main(void)
{
    // struct sigaction    sa_struct;

    // sa_struct = ft_init_sa_struct();
	ft_set_parent_signals();
    pause();
    return(0);
}
