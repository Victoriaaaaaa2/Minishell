
#include "../../includes/minishell.h"

void	init_data_new(t_data *data, char *line)
{
	data->line = line;
    data->token_begin = NULL;
    data->token = NULL;
	data->cur = 0;
	data->building_word = 0;
	data->status = 0;
	data->part_begin = NULL;
}

int	is_meta_char(char c)
{
	return (c == '|' || c == '<' || c == '>' || c == '(' || c == ')'
		|| c == ' ' || c == '\t' || c == '\n' || c == '&');
}

int	is_control_operator(char c)
{
	return (c == '\n' || c == '|' || c == '&' || c == '(' || c == ')');
}