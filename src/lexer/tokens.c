
#include "../../includes/minishell.h"

int     ft_part_len(char *line, int cur, int status)
{
    int len;

    len = 0;
    if (status == 0)
    {
        while (line[cur + len] && line[cur + len] != '\'' && line[cur + len] != '"' && !is_meta_char(line[cur + len]))
            len++;
    }
    else if (status == 1)
    {
        while (line[cur + len] && line[cur + len] != '\'')
            len++;
    }
    else if (status == 2)
    {
        while (line[cur + len] && line[cur + len] != '"')
            len++;
    }
    if (status != 0 && !line[cur + len]) // other quote not found --> error
        return (-1);
    return (len);
}

void	   ft_create_part(t_data *data)
{
	t_part	*part;
	t_list	*new;
    int     part_len;
    // int     i;

	// if (ft_not_required_char(data->line))
	// 	error_exit("");
	part = (t_part *)malloc(sizeof(t_part));
	if (!part)
		error_exit("ft_create_part: t_part malloc error\n", data);
    if (data->status != 0) //skip the opening quote
        data->cur++;
    part_len = ft_part_len(data->line, data->cur, data->status);
    if (part_len == -1 && data->status == 1)
        error_exit("single quote not closed\n", data);
    if (part_len == -1 && data->status == 2)
        error_exit("double quote not closed\n", data);
    // part->str = malloc(sizeof(char) * (part_len + 1));
    part->str = ft_substr(data->line, data->cur, part_len);
    if (!part->str)
        error_exit("ft_create_part: part->str malloc error\n", data);
    // i = 0;
    // while (i < part_len)
    // {
    //     part->str[i] = data->line[data->cur + i];
    //     i++;
    // }
    // part->str[i] = '\0';
    part->status = data->status;
	new = ft_lstnew(part);
	if (!new)
		error_exit("ft_create_part: t_list for t_part malloc error\n", data);
	ft_lstadd_back(&data->part_begin, new);
    data->cur += part_len; //updating the current index to the end of the part
    if (data->status != 0) //skip the closing quote
        data->cur++;
    data->status = 0;
}

void	create_word(t_data *data)
{
	data->token = ft_new_word_token(data);
	ft_lstadd_back_token(&data->token_begin, data->token);
	data->building_word = 0;
}

void	create_token_operator(t_data *data)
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
