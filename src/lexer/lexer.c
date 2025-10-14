
#include "../../includes/minishell.h"

static void	jump_spaces(t_data *data)
{
	while (data->line[data->cur] == ' ')
        data->cur++;
}

static int	create_word(t_data *data)
{
	data->token = ft_new_word_token(data);
	if (!data->token)
		return (-1);
	ft_lstadd_back_token(&data->token_begin, data->token);
	data->building_word = 0;
	return (0);
}

static void	create_token_operator(t_data *data)
{
	if ((data->line[data->cur] == '&' && data->line[data->cur + 1] == '&')
		|| (data->line[data->cur] == '|' && data->line[data->cur + 1] == '|')
		|| (data->line[data->cur] == '<' && data->line[data->cur + 1] == '<')
		|| (data->line[data->cur] == '>' && data->line[data->cur + 1] == '>'))
	{
		data->token = ft_lstnew_token(data);
		ft_lstadd_back_token(&data->token_begin, data->token);
		data->cur++;
	}
	else
	{
		data->token = ft_new_metachar_token(data);
		ft_lstadd_back_token(&data->token_begin, data->token);
	}
	data->cur++;
}

void	lexer(char *line, t_data *data)
{
	init_data(data, line);
    while(data->line[data->cur])
    {
        jump_spaces(data);
        if (data->line[data->cur] && !is_meta_char(data->line[data->cur]))
		{
			if (create_word(data) == -1)
				return ; //implement cleanup
		}
		else if (data->line[data->cur] && data->line[data->cur] != ' ')
			create_token_operator(data);
    }
}
