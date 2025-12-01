/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:49:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/12/01 14:47:17 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

volatile sig_atomic_t	g_sig_flag = 0;

static void	clean_up_shell_state(t_data *data)
{
	g_sig_flag = 0;
	data->signal_received = 0;
	data->cur = 0;
}

static void	ft_sigint_during_rl(t_data *data)
{
	data->status = 128 + SIGINT;
	free(data->line);
}

static void	ft_add_history(t_data *data)
{
	if (data->line && data->line[0] != '\0')
		add_history(data->line);
}

static void	ft_handle_signals(t_data *data)
{
	if (data->status == 128 + SIGQUIT)
		write(2, "Quit (core dumped)\n", 19);
	else if (data->signal_received == 128 + SIGINT)
		write(2, "\n", 1);
}

int	main(int argc, char **argv, char **envp)
{
	t_data	data;

	((void)(argc), (void)(argv));
	ft_init_data_and_envp_lst(&data, envp);
	while (1)
	{
		ft_setsig_main_process();
		clean_up_shell_state(&data);
		if (isatty(STDIN_FILENO) && isatty(STDOUT_FILENO))
			data.line = readline("shell-sur-Marne> ");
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
			ft_sigint_during_rl(&data);
			continue ;
		}
		if (!data.line)
		{
			if (isatty(STDIN_FILENO) && isatty(STDERR_FILENO))
				return (write(1, "exit\n", 5), ft_clean_up(&data), data.status);
			else
				return (ft_clean_up(&data), data.status);
		}
		ft_add_history(&data);
		if (parser(&data) == NULL)
			continue ;
		ft_setsig_parent();
		data.status = ft_recursive_exec(data.ast, &data, data.envp_list, -1);
		ft_handle_signals(&data);
		ft_light_clean_up(&data);
	}
}
