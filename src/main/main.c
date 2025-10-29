/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:49:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/28 11:03:13 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../includes/minishell.h"

volatile sig_atomic_t	g_sig_flag = 0;
// int						g_exit_status = 0;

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

int	ft_print_title()
{
	int		fd;
	char	*line;

	fd = open("src/main/title.txt", O_RDONLY);
	if (fd == -1)
		return (-1);
	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}

void	clean_up_shell_state(t_data *data)
{
	g_sig_flag = 0;
	data->signal_received = 0;
	data->cur = 0;
}

int	main(int argc, char **argv, char **envp)
{
	t_data		data;

	((void)(argc), (void)(argv));
	if (ft_print_title() == -1)
		return (ft_putstr_fd("title print error", 2), 1);
	init_data(&data);
	init_envp_list(envp, &data);
	while (1)
	{
		printf("data.status=%d\n", data.status);
		ft_setsig_main_process();
		clean_up_shell_state(&data);
		if (isatty(STDIN_FILENO))
			data.line = readline("\001\033[38;5;99m\002shell-sur-Marne> \001\033[0m\002");
		else
		{
			char *gnl_line;
			gnl_line = get_next_line(STDIN_FILENO);
			if (gnl_line)
			{
				data.line = ft_strtrim(gnl_line, "\n");
				free(gnl_line);
			}
		}
		if (g_sig_flag == 128 + SIGINT)
		{
			data.status = 128 + SIGINT;
			free(data.line);
			continue;
		}
		if (!data.line) //With Ctrl + D pressed, readline returns NULL
			return (printf("exit\n"), ft_clean_up(&data), data.status);
		if (data.line && data.line[0] != '\0')
			add_history(data.line);
		if (parser(&data) == NULL)
			continue;
		// ft_print_token_list(data.token_begin);
		// btree_apply_by_level(data.ast, print_item);
		ft_setsig_parent();
		data.status = ft_recursive_exec(data.ast, &data, data.envp_list, -1);
		if (data.status == 128 + SIGQUIT)
			write(2, "Quit (core dumped)\n", 19);
		else if (data.signal_received == 128 + SIGINT)
			write(2, "\n", 1);
		// else if (data.signal_received == 128 + SIGSEGV)
		// 	write(2, "Segmentation fault (core dumped)\n", 33);
		ft_light_clean_up(&data);
	}
	// return (printf("exit\n"), ft_clean_up(&data), data.status);
}
