
#include "../../includes/minishell.h"

static void	jump_spaces_new(t_data *data)
{
	while (data->line[data->cur] == ' ')
        data->cur++;
}

t_data	lexer_new(char *line)
{
	t_data	data;

	init_data_new(&data, line);

    while(data.line[data.cur])
    {
        jump_spaces_new(&data);
        if (!is_meta_char(data.line[data.cur]))
        {
            data.building_word = 1;
            if (data.line[data.cur] == '\'')
                data.status = 1;
            else if (data.line[data.cur] == '"')
                data.status = 2;
            ft_create_part_new(&data);
        }
        // commented because two functions to implement:
        // if (is_meta_char(data.line[data.cur]))
        // {
        //     if (data.building_word)
        //         create_word_new(&data); //to implement
        //     create_token_operator_new(&data); //to implement
        // }
    }
    return (data);
}