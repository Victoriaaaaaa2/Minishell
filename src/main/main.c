/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:49:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/11/28 16:17:33 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

volatile sig_atomic_t	g_sig_flag = 0;

void	ft_print_envp_list(t_list *envp_list)
{
	int	i;

	i = 0;
	if (!envp_list)
		printf("empty envp list\n");
	else
		printf("envp list exists\n");
	while (envp_list)
	{
		printf("node %d:\n", i);
		printf("key: %s\n", ((t_env *)(envp_list->cont))->key);
		printf("value: %s\n", ((t_env *)(envp_list->cont))->value);
		printf("\n");
		envp_list = envp_list->next;
		i++;
	}
}

void	clean_up_shell_state(t_data *data)
{
	g_sig_flag = 0;
	data->signal_received = 0;
	data->cur = 0;
}



int	main(int argc, char **argv, char **envp)
{
	t_data	data;

	((void)(argc), (void)(argv));
	init_data(&data);
	init_envp_list(envp, &data);
	while (1)
	{
		ft_setsig_main_process();
		clean_up_shell_state(&data);
		if (isatty(STDIN_FILENO) && isatty(STDOUT_FILENO))
			data.line = readline("\001\033[38;5;99m\002shell-sur-Marne> \001\033[0m\002");
		if (g_sig_flag == 128 + SIGINT)
		{
			data.status = 128 + SIGINT;
			free(data.line);
			continue ;
		}
		if (!data.line)
			return (printf("exit\n"), ft_clean_up(&data), data.status);
		if (data.line && data.line[0] != '\0')
			add_history(data.line);
		if (parser(&data) == NULL)
			continue ;
		ft_setsig_parent();
		data.status = ft_recursive_exec(data.ast, &data, data.envp_list, -1);
		if (data.status == 128 + SIGQUIT)
			write(2, "Quit (core dumped)\n", 19);
		else if (data.signal_received == 128 + SIGINT)
			write(2, "\n", 1);
		ft_light_clean_up(&data);
	}
}
