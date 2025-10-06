
#include "../../includes/minishell.h"

static void	jump_spaces(t_data *data)
{
	while (data->line[data->cur] == ' ')
        data->cur++;
}

void	lexer(t_data *data, char *line)
{
	// t_data	data;

	// init_data(&data, line);

    while(data->line[data->cur])
    {
        jump_spaces(data);

        while (data->line[data->cur] && !is_meta_char(data->line[data->cur]))
        {
            data->building_word = 1;
            if (data->line[data->cur] == '\'')
                data->status = 1;
            else if (data->line[data->cur] == '"')
                data->status = 2;
            ft_create_part(&data);
        }
		if (data->building_word)
			create_word(&data);
		if (data->line[data->cur] && data->line[data->cur] != ' ')
			create_token_operator(&data);
    }
}
