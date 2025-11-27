/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_fdes.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 17:17:37 by bkaras-g          #+#    #+#             */
/*   Updated: 2025/11/26 17:17:59 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_close_fds(int fd_in, int fd_out)
{
	if (fd_in != -1)
		close(fd_in);
	if (fd_out != -1)
		close(fd_out);
}

void	ft_close_all_pipes_fds(t_data *data)
{
	t_list	*pfd_cur;

	pfd_cur = data->pfd_list;
	while (pfd_cur)
	{
		if (close(((int *)(pfd_cur->cont))[0]) == -1)
			ft_exit_msh(EXIT_FAILURE,
				"ft_close_all_pipes_fds: pfd[0] close fail", data);
		if (close(((int *)(pfd_cur->cont))[1]) == -1)
			ft_exit_msh(EXIT_FAILURE,
				"ft_close_all_pipes_fds: pfd[1] close fail", data);
		pfd_cur = pfd_cur->next;
	}
}
