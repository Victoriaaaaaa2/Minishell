/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 14:51:39 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/10 13:28:26 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_pwd(char **argv, t_list *envp_list)
{
	char	*cwd;
	
	cwd = getcwd(NULL, 0);
	if (!cwd)
		perror(argv[0]);
	else
	{
		ft_putendl_fd(cwd, 1);
		free(cwd);
	}
	return (0);
}
