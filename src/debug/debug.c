/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 19:14:44 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/15 18:14:26 by zhwu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

const char	*token_type_to_str(t_token_type type)
{
	switch (type)
	{
	case WORD:
		return ("WORD");
	case PIPE:
		return ("PIPE");
	case REDIR_IN:
		return ("REDIR_IN");
	case REDIR_OUT:
		return ("REDIR_OUT");
	case REDIR_APPEND:
		return ("REDIR_APPEND");
	case HEREDOC:
		return ("HEREDOC");
	case SINGLE_AND:
		return ("SINGLE_AND");
	case AND:
		return ("AND");
	case OR:
		return ("OR");
	case PAREN_OPEN:
		return ("PAREN_OPEN");
	case PAREN_CLOSE:
		return ("PAREN_CLOSE");
	default:
		return ("UNKNOWN");
	}
}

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
	}
}

void	ft_print_token_list(t_list *token_list)
{
	int	i;

	i = 0;
	if (!token_list)
		printf("empty token list!\n");
	else
	{
		while (token_list)
		{
			printf("\n");
			printf("token list node num %d:\n", i);
			printf("token type: %s\n", token_type_to_str(((t_token *)(token_list->content))->type));
			printf("token name: %s\n", ((t_token *)(token_list->content))->name);
			// printf("parts:\n");
			// ft_print_part_list(token_list->part_begin);
			token_list = token_list->next;
			i++;
		}
	}
}

void	ft_print_part_list(t_list *list_begin)
{
	int	i;

	i = 0;
	if (!list_begin)
		printf("empty part list!\n");
	else
	{
		while (list_begin)
		{
			printf("\n");
			printf("     part list node num %d:\n", i);
			printf("     part list node str: %s\n",
				((t_part *)(list_begin->content))->str);
			printf("     part list node status: %d\n",
				((t_part *)(list_begin->content))->status);
			list_begin = list_begin->next;
			i++;
		}
	}
}

void print_ast(t_ast *n,int d){
    if(!n) return;
    for(int i=0; i < d; i++)
		printf("  ");
    switch(n->type){
        case NODE_COMMAND:
            printf("NODE_COMMAND");
            for(int i=0;n->u_ast.cmd.argv && n->u_ast.cmd.argv[i];i++)
                printf(" %s", n->u_ast.cmd.argv[i]);
            printf("\n");
            for(t_list *r=n->u_ast.cmd.redirs_in; r ; r=r->next){
                for(int i=0;i<d+1;i++) printf("  ");
                printf("REDIRS IN %d -> %s\n", ((t_redir *)(r->content))->redir_type, ((t_redir *)(r->content))->target);
            }
			for(t_list *r=n->u_ast.cmd.redirs_out; r ; r=r->next){
                for(int i=0;i<d+1;i++) printf("  ");
                printf("REDIRS OUT %d -> %s\n", ((t_redir *)(r->content))->redir_type, ((t_redir *)(r->content))->target);
            }
            break;

        case NODE_PIPE:
            printf("PIPE\n");
            print_ast(n->u_ast.s_op.left,d+1);
            print_ast(n->u_ast.s_op.right,d+1);
            break;

        case NODE_AND:
            printf("AND\n");
            print_ast(n->u_ast.s_op.left,d+1);
            print_ast(n->u_ast.s_op.right,d+1);
            break;

        case NODE_OR:
            printf("OR\n");
            print_ast(n->u_ast.s_op.left,d+1);
            print_ast(n->u_ast.s_op.right,d+1);
            break;
    }
}

size_t	ft_get_nb_childs_left(t_ast	*root)
{
	size_t	res;

	res = 0;
	if (root->type == NODE_COMMAND)
		return (0);
	while (root->type != NODE_COMMAND)
	{
		root = root->u_ast.s_op.left;
		res++;
	}
	return (res);
}

size_t	ft_nb_nodes_per_depth(t_ast *root, size_t depth)
{
	size_t	i;
	size_t	res;

	i = 0;
	res = 0;
	(void)root;
	while (i < depth)
	{

	}
	return (res);
}
/*
* function not finished: handling of line printing to improve (need to print all
* the nodes before printing a newline), blanks printing to modify (need to use
* the total depth of the tree and not the nb of childs at the far left side of the tree)
*/
void	ft_print_ast_simple(t_ast *main_root, t_ast *cur_root, size_t depth, size_t nb_nodes_printed)
{
	size_t	nb_childs_left;
	size_t	blank_width;
	size_t	i;

	//writing blanks before the root node
	blank_width = 4;
	nb_childs_left = ft_get_nb_childs_left(cur_root);
	// printf("%zu childs at the left for node %s\n", nb_childs_left, ast_type_to_str(root->type));
	i = nb_childs_left * blank_width;
	printf("i: %zu\n", i);
	write(1, " ", i);
	//writing the root node
	if (cur_root->type == NODE_COMMAND) //base case
	{
		// write(1, "NODE_COMMAND\n", 8);
		printf("%s", cur_root->u_ast.cmd.argv[0]);
		fflush(stdout);
		nb_nodes_printed++;
		if (nb_nodes_printed == ft_nb_nodes_per_depth(main_root, depth))
		{
			write(1, "\n", 1);
			nb_nodes_printed = 0;
		}
		return ;
	}
	else
	{
		if (cur_root->type == NODE_AND)
			write(1, "AND", 3);
		else if (cur_root->type == NODE_OR)
			write(1, "OR", 2);
		else if (cur_root->type == NODE_PIPE)
			write(1, "PIPE", 4);
		nb_nodes_printed++;
		if (nb_nodes_printed == ft_nb_nodes_per_depth(main_root, depth))
		{
			write(1, "\n", 1);
			//writing the links between the nodes (branches between levels)
			i = (blank_width / 2 * nb_childs_left) + (blank_width * depth);
			write(1, " ", i);
			write(1, "/", 1);
			write(1, " ", blank_width);
			write(1, "\\", 1);
			write(1, "\n", 1);
			nb_nodes_printed = 0;
		}
		//recursive call
		ft_print_ast_simple(main_root, cur_root->u_ast.s_op.left, depth + 1, nb_nodes_printed);
		ft_print_ast_simple(main_root, cur_root->u_ast.s_op.right, depth + 1, nb_nodes_printed);
	}
}

int	main(void)
{
	char	*line;
	// t_ast	*ast;
	t_data	data;

	while (1)
	{
		line = readline("minishell>");
		if (!line)
			break ;
		if (line && line[0] != '\0')
			add_history(line);
		if (!line)
			break ;
		// ast = parser(line);
		lexer(&data);
		if (!data.line) //if quotes not closing
			continue;
		ft_print_token_list(data.token_begin);
		// print_ast(ast, 0);
		// ft_print_ast_simple(ast, 0);

		//cleanup
	}
	rl_clear_history();
	return (0);
}

//main to check the ft_search_and_or_root() function
// int	main(void)
// {
// 	char	*line;
// 	t_data	data;
// 	t_token	*root;
// 	size_t	len;
// 	size_t	root_idx;

// 	// t_ast	*ast;

// 	while (1)
// 	{
// 		root_idx = 0;
// 		len = 9;
// 		root = NULL;
// 		line = readline("minishell>");
// 		if (line && line[0] != '\0')
// 			add_history(line);
// 		if (!line)
// 			break ;
// 		// ast = parser(line);
// 		data = lexer(line);
// 		// ft_print_token_list(data.token_begin);
// 		data.token = data.token_begin;
// 		// while (data.token)
// 		// {
// 		// 	data.token = data.token->next;
// 		// 	len++;
// 		// }
// 		// data.token = data.token_begin;
// 		printf("len: %zu\n", len);
// 		root = ft_search_and_or_root(data.token, len, &root_idx);
// 		printf("root: %p\n", root);
// 		if (root)
// 			printf("\nroot node: %s\n", token_type_to_str(root->type));
// 		printf("root index: %zu\n", root_idx);
// 		// root = ft_
// 		// ft_free_token(&data.token_begin);
// 		// print_ast(ast, 0);
// 		free(line);
// 	}
// 	return (0);
// }

// char	**mysh_split_line(char *line)
// {
// 	int		buffer_size;
// 	int		position;
// 	char	**tokens;
// 	char	*token;

// 	buffer_size = MYSH_TOK_BUFFER_SIZE;
// 	position = 0;
// 	tokens = (char **)malloc(sizeof(char *) * buffer_size);
// 	token = strtok(line, MYSH_TOK_DELIM);
// 	while (token)
// 	{
// 		tokens[position++] = token;
// 		token = strtok(NULL, MYSH_TOK_DELIM);
// 	}
// 	tokens[position] = NULL;
// 	return (tokens);
// }
