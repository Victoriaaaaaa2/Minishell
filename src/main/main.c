/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkaras-g <bkaras-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 15:49:33 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/22 11:41:22 by bkaras-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

const char	*ast_type_to_str(t_node_type type)
{
	switch (type)
	{
	case NODE_AND:
		return ("NODE_AND");
	case NODE_OR:
		return ("NODE_OR");
	case NODE_PIPE:
		return ("NODE_PIPE");
	case NODE_COMMAND:
		return ("NODE_COMMAND");
	default:
		return ("NO_TYPE");
	}
}

void print_item(int item, int current_level, int is_first_elem)
{
	const char	*type;

	type = ast_type_to_str(item);
	if (!type)
		return ;
	printf("Value: %s, Level: %d, Is First: %d\n", type, current_level, is_first_elem);
}

typedef struct s_app
{
	int		level;
	int		level_i;
	int		*is_first;
	// int		is_first;
	void	(*applyf)(int a, int b, int c);
}	t_app;

int	btree_level_count(t_ast *root)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (root->type == NODE_COMMAND)
		return (0);
	i = btree_level_count(root->u_ast.s_op.left);
	j = btree_level_count(root->u_ast.s_op.right);
	if (i > j)
		return (i + 1);
	else
		return (j + 1);
}

void	apply_at_level(t_ast *root, t_app self)
{
	if (root == 0)
		return ;
	if (!self.level_i)
	{
		self.applyf(root->type, self.level, *self.is_first);
		if (*self.applyf)
		       *self.is_first = 0;
	}
	// if (!self->level_i)
	// {
	// 	self->applyf(root->type, self->level, self->is_first);
	// 	if (self->is_first)
	// 	       self->is_first = 0;
	// }
	else if (self.level_i > 0)
	{
		self.level_i--;
		apply_at_level(root->u_ast.s_op.left, self);
		apply_at_level(root->u_ast.s_op.right, self);
	}
}

void	btree_apply_by_level(t_ast *root,
		void (*applyf)(int item, int current_level, int is_first_elem))
{
	int		count;
	int		level;
	int		is_first;
	t_app	self;

	level = 0;
	count = btree_level_count(root);
	while (level < count)
	{
		self.applyf = applyf;
		is_first = 1;
		self.level = level;
		self.level_i = level;
		self.is_first = &is_first;
		// self.is_first = 1;
		apply_at_level(root, self);
		level++;
	}
}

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
		//handle signal global var check here
		if (!line || ft_strchr(line, EOF))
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
		// btree_apply_by_level(data.ast, print_item);
		g_exit_status = exec(data.ast, &data, data.envp_list);
		ft_clean_up(&data);
	}
	rl_clear_history();
	return (g_exit_status);
}
