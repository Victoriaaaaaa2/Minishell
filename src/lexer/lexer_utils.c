
#include "../../includes/minishell.h"

void	init_data(t_data *data, char *line)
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

int	is_valid_char(char c)
{
	if (c == '\t' || c == '\n')
		return (1);
	if (c >= 0x20 && c <= 0x7E)
		return (1);
	return (0);
}
