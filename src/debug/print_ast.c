/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_ast.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 12:13:14 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/19 17:59:15 by zhwu             ###   ########.fr       */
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

void print_item(int item, int current_level, 
	int is_first_elem, t_ast *ast, int count)
{
	const char	*type;
	int			i;
	int			space;

	type = ast_type_to_str(item);
	if (!type)
		return ;
	if (is_first_elem && current_level)
	{
		printf("\n");
		space = (count - current_level) * 3;
		while (space > 0)
		{
			printf(" ");
			space--;
		}
		printf("/   ");
		space = (count - current_level / 2) / 2;
		while (space)
		{
			printf(" ");
			space--;
		}
		printf("\\\n");
	}
	if (item == NODE_COMMAND)
	{
		i = 0;
		while (ast->u_ast.cmd.argv[i])
		{
			printf(" %s", ast->u_ast.cmd.argv[i]);
			i++;
		}
		printf("   ");
	}
	else
	{
		space = (count - current_level * 2) * 2;
		while (space > 0)
		{
			printf(" ");
			space--;
		}
		printf("%s ", type);
	}
}

typedef struct s_app
{
	int		level;
	int		level_i;
	int		*is_first;
	void	(*applyf)(int a, int b, int c, t_ast *d, int count);
}	t_app;

int	btree_level_count(t_ast *root)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (root->type == NODE_COMMAND)
		return (1);
	i = btree_level_count(root->u_ast.s_op.left);
	j = btree_level_count(root->u_ast.s_op.right);
	if (i > j)
		return (i + 1);
	else
		return (j + 1);
}

void	apply_at_level(t_ast *root, t_app self, int count)
{
	if (root == 0)
		return ;
	if (!self.level_i)
	{
		self.applyf(root->type, self.level, *self.is_first, root, count);
		if (*self.applyf)
		       *self.is_first = 0;
	}
	else if (self.level_i > 0)
	{
		self.level_i--;
		if (root->type != NODE_COMMAND)
		{
            if (root->u_ast.s_op.left)
                apply_at_level(root->u_ast.s_op.left, self, count);
            if (root->u_ast.s_op.right)
                apply_at_level(root->u_ast.s_op.right, self, count);
		}
		else
			return ;
	}
}

void	btree_apply_by_level(t_ast *root,
		void (*applyf)(int item, int current_level, int is_first_elem, t_ast *ast, int count))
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
		apply_at_level(root, self, count);
		level++;
	}
	printf("\n");
}
