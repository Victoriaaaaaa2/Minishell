/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 19:14:44 by zhwu              #+#    #+#             */
/*   Updated: 2025/10/07 18:20:26 by zhwu             ###   ########.fr       */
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

void	ft_print_token_list(t_token *token_list)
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
			printf("token type: %s\n", token_type_to_str(token_list->type));
			printf("token name: %s\n", token_list->name);
			printf("parts:\n");
			ft_print_part_list(token_list->part_begin);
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
    for(int i=0;i<d;i++) printf("  ");
    switch(n->type){
        case NODE_COMMAND:
            printf("COMMAND");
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

int	main(int argc, char **argv, char **envp)
{
	char	*line;
	t_data	data;
	// t_ast	*ast;

	(void)argc;
	(void)argv;
	while (1)
	{
		line = readline("minishell>");
		if (!line)
			break ;
		if (line && line[0] != '\0')
			add_history(line);
		init_data(&data, line);
		init_envp_list(envp, &data);
		parser(&data);
		// ft_print_token_list(data.token_begin);
		// ft_lstclear_token(&data.token_begin);
		print_ast(data.ast, 0);
		clean_up(&data);
	}
	rl_clear_history();
	return (0);
}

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
