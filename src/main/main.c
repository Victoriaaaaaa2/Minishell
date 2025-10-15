/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:49:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/15 12:20:09 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// int	mysh_launch(char **args, char **envp)
// {
// 	pid_t	pid;
// 	pid_t	wpid;
// 	int		status;

// 	pid = fork();
// 	if (!pid)
// 		execute(args[0], envp);
// 	else
// 	{
// 		wpid = waitpid(pid, &status, WUNTRACED);
// 		if (wpid == -1)
// 		{
// 			printf("waitpid\n");
// 			exit(1);
// 		}
// 		while (!WIFEXITED(status) && !WIFSIGNALED(status))
// 		{
// 			wpid = waitpid(pid, &status, WUNTRACED);
// 			if (wpid == -1)
// 			{
// 				printf("waitpid\n");
// 				exit(1);
// 			}
// 		}
// 	}
// 	return (1);
// }

// int	mysh_execute(char **args, char **envp)
// {
// 	int				i;
// 	const char		*builtin_cmd[] = {
// 		"cd",
// 		"help",
// 		"exit"
// 	};
// 	t_builtin_func	*builtin_func;

// 	builtin_func = (t_builtin_func *)malloc(sizeof(t_builtin_func) * 3);
// 	if (!builtin_func)
// 		return (1);
// 	builtin_func[0] = mysh_cd;
// 	builtin_func[1] = mysh_help;
// 	builtin_func[2] = mysh_exit;
// 	if (args[0] == NULL)
// 		return (1);
// 	i = 0;
// 	while (i < 3)
// 	{
// 		if (!ft_strncmp(args[0], builtin_cmd[i], ft_strlen(args[0])))
// 			return ((*builtin_func[i])(args));
// 		i++;
// 	}
// 	return(mysh_launch(args, envp));
// }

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
		line = readline("minishell>");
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
		// g_exit_status = exec(data.ast, &data, data.envp_list);
		ft_clean_up(&data);
	}
	rl_clear_history();
	return (g_exit_status);
}
