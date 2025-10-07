
#include "../../includes/minishell.h"

size_t  ft_search_and_or_root(t_token *t_begin, size_t len);
//searches for the root AND/OR node. 
//len indicates the length of the token list to analyze
//len == 0 means to search through the entire list
//returns 0 if no AND/OR node found, or the index of the AND/OR node found
t_ast *ft_parse_and_or(t_token *t_begin, size_t root_idx);
t_ast *ft_parse_pipe(t_token *t_begin);
//both parse pipe and parse_and_or functions return a t_ast root node
t_ast   *ft_parse_cmd(t_token *cmd_begin);
//returns a t_ast t_cmd node

t_ast *ft_parse_and_or(t_token *t_begin, size_t root_idx)
{
    // if (ft_search_root)
}