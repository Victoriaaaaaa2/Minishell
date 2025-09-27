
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

void	ft_create_part_new(t_data *data)
{
	t_part	*part;
	t_list	*new;
    int     part_len;
    int     i;
	// int		status; // 0: normal, 1: in single quote, 2: in double quote

	part = (t_part *)malloc(sizeof(t_part));
	if (!part)
		error_exit("ft_create_part_new: t_part malloc error\n", data);
    if (data->status != 0) //skip the opening quote 
        data->cur++;
    part_len = ft_part_len(data->line, data->cur, data->status);
    if (part_len == -1 && data->status == 1)
        error_exit("single quote not closed\n", data);
    if (part_len == -1 && data->status == 2)
        error_exit("double quote not closed\n", data);
    part->str = malloc(sizeof(char) * (part_len + 1));
    if (!part->str)
        error_exit("ft_create_part_new: part->str malloc error\n", data);
    i = 0;
    while (i < part_len)
    {
        part->str[i] = data->line[data->cur + i];
        i++;
    }
    part->str[i] = '\0';
    part->status = data->status;
	new = ft_lstnew(part);
	if (!new)
		error_exit("ft_create_part_new: t_list for t_part malloc error\n", data);
	ft_lstadd_back(&data->part_begin, new);
    data->cur += i; //updating the current index to the end of the part
    if (data->status != 0) //skip the closing quote
        data->cur++;
    data->status = 0;
}