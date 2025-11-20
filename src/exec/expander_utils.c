/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:04:35 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/20 15:27:47 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*ft_strjoin_expand(char *s1, char *s2, t_data *data)
{
	char	*str;

	if (s2 == (char *)1)
		return (s1);
	if (!s2)
	{
		free(s1);
		ft_exit_msh(EXIT_FAILURE, "expander: malloc failed", data);
	}
	if (!s1)
		return (s2);
	str = ft_strjoin(s1, s2);
	if (!str)
	{
		free(s1);
		free(s2);
		ft_exit_msh(EXIT_FAILURE, "get_dollar: malloc failed", data);
	}
	(free(s1), free(s2));
	return (str);
}

bool	is_char_to_expand(char c, bool first_char)
{
	if (first_char)
		return (ft_isalpha(c) || c == '_');
	else
		return (ft_isalnum(c) || c == '_');
}

bool	is_quotes(char c)
{
	return (c == '\'' || c == '\"');
}

