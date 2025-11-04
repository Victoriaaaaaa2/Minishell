/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 14:51:39 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/04 13:31:08 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_pwd_builtin(char **argv)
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
