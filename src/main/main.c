/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: Invalid date        by                   #+#    #+#             */
/*   Updated: 2025/10/23 11:13:10 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../includes/minishell.h"

volatile sig_atomic_t	g_sig_flag = 0;
int						g_exit_status = 0;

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
		printf("key: %s\n", ((t_env *)(envp_list->content))->key);
		printf("value: %s\n", ((t_env *)(envp_list->content))->value);
		printf("\n");
		envp_list = envp_list->next;
		i++;
	}
}

void	clean_up_shell_state(void)
{
	g_exit_status = 0;
}

void	ft_display_new_line()
{
	printf("\n");
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	g_sig_flag = 0;
	// rl_replace_line("minis32hell> ", 1);
}

int	main(int argc, char **argv, char **envp)
{
	t_data		data;
	char		*line;

	line = NULL;
	(void)(argc);
	(void)(argv);
	ft_set_parent_signals();
	while (1)
	{
		line = readline("minishell> ");
		// if (g_sig_flag == SIGINT)
		// {
		// 	ft_display_new_line();
		// 	continue;
		// }
		if (!line || ft_strchr(line, EOF)) //need to catch Ctrl + D here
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
		g_exit_status = ft_recursive_exec(data.ast, &data, data.envp_list, -1);
		ft_clean_up(&data);
	}
	rl_clear_history();
	return (g_exit_status);
}
