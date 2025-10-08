
#include "../../includes/minishell.h"

t_token  *ft_search_and_or_root(t_token *t_begin, size_t len, size_t *root_idx);
//searches for the root AND/OR node (so it logically avoids the tokens under parenthesis)
//returns NULL if no AND/OR node found, or the token of the AND/OR root node found
//saves the root index in the root_idx var
t_token	*ft_search_pipe(t_token *t_begin, size_t len,size_t *root_idx);
t_ast *ft_parse_and_or(t_data *data, t_token *t_begin, size_t len);
//len indicates the length of the token list to analyze
//len == 0 means to search through the entire list
t_ast *ft_parse_pipe(t_token *t_begin);
//both parse pipe and parse_and_or functions return a t_ast root node
t_ast   *ft_parse_cmd(t_token *cmd_begin);
//returns a t_ast t_cmd node

t_ast *ft_parse_and_or(t_data *data, t_token *t_begin, size_t len)
{
	size_t	root_idx;
	t_token	*root_token;
	t_ast	*root_ast;

	root_ast = malloc(sizeof(t_ast)); //init function to free if not NULL ?
	if (!root_ast)
		error_exit("ft_parse_and_or: root_ast malloc fail", data);
	root_token = malloc(sizeof(t_token));
	root_token = ft_search_and_or_root(t_begin, len, &root_idx);
	if (!root_token) //if no AND OR root
	{
		root_token = ft_search_pipe(t_begin, len, &root_idx);
		if (root_token) //if pipe found
			root_ast = ft_parse_pipe(t_begin); //parse_and_or inside parse_pipe
		else
			root_ast = ft_parse_cmd(t_begin); //parse_and_or inside parse_cmd
		return (root_ast);
	}
	root_ast->type = root_token->type; //t_node_type changed to correspond to t_token_type
	root_ast->u_ast.s_op.left = ft_parse_and_or(data, t_begin, root_idx);
	root_ast->u_ast.s_op.right = ft_parse_and_or(data, root_token->next, 0);
	return (root_ast);
}
/*
* reinitialize root_idx to 0 if no and_or root token is found
*/
t_token  *ft_search_and_or_root(t_token *t_begin, size_t len, size_t *root_idx)
{

}

