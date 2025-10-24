/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:49:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/24 11:50:04 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	ft_print_envp_list(t_list *envp_list)
{
	int	i;

	i = 0;
	if (!envp_list)
		printf("empty envp list\n");
	else
		printf("envp list exists\n");
	// while (envp_list)
	// {
	// 	printf("node %d:\n", i);
	// 	printf("key: %s\n", ((t_env *)(envp_list->content))->key);
	// 	printf("value: %s\n", ((t_env *)(envp_list->content))->value);
	// 	printf("\n");
	// 	envp_list = envp_list->next;
	// 	i++;
	// }
}

void	clean_up_shell_state(void)
{
	g_exit_status = 0;
}

int	main(int argc, char **argv, char **envp)
{
	t_data		data;
	char		*line;

	line = NULL;
	g_exit_status = 0;
	(void)(argc);
	(void)(argv);
	while (1)
	{
		if (isatty(STDIN_FILENO))
			line = readline("minishell>");
		else //necessary for the tester, may be wrong (tester segfaults all
		//the time)
		{
			char *gnl_line;
			gnl_line = get_next_line(STDIN_FILENO);
			line = ft_strtrim(line, "\n");
			free(gnl_line);
		}
		if (!line)
		{
			clean_up_shell_state();
			break;
		}
		if (line && line[0] != '\0')
			add_history(line);
		init_data(&data, line);
		init_envp_list(envp, &data);
		if (parser(&data) == NULL)
			continue;
		// ft_print_token_list(data.token_begin);
		// btree_apply_by_level(data.ast, print_item);
		// g_exit_status = ft_recursive_exec(data.ast, &data, data.envp_list, -1);
		ft_clean_up(&data);
	}
	rl_clear_history();
	return (g_exit_status);
}
