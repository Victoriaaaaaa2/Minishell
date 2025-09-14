/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/14 17:51:46 by zhwu              #+#    #+#             */
/*   Updated: 2025/09/14 20:59:41 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	mysh_builtin_nums(const char *builtin_cmd[3])
{
	return (sizeof(builtin_cmd) / sizeof(builtin_cmd[0]));
}
