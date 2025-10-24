// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   expander.c                                         :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: zhwu <zhwu@student.42.fr>                  +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/10/13 18:15:24 by bkaras-g          #+#    #+#             */
// /*   Updated: 2025/10/22 21:41:31 by zhwu             ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

// #include "../../includes/minishell.h"
// //functions from the lexer to adapt to save strings post-expansion
// //warning: do NOT remove single or double quotes that appeared with expansions
// int     ft_part_len(char *line, int cur, int status)
// {
//     int len;

//     len = 0;
//     if (status == 0)
//     {
//         while (line[cur + len] && line[cur + len] != '\'' && line[cur + len] != '"' && !is_meta_char(line[cur + len]))
//             len++;
//     }
//     else if (status == 1)
//     {
//         while (line[cur + len] && line[cur + len] != '\'')
//             len++;
//     }
//     else if (status == 2)
//     {
//         while (line[cur + len] && line[cur + len] != '"')
//             len++;
//     }
//     if (status != 0 && !line[cur + len]) // other quote not found --> error
//         return (-1);
//     return (len);
// }

// void	   ft_create_part(t_data *data)
// {
// 	t_part	*part;
// 	t_list	*new;
//     int     part_len;

// 	part = (t_part *)malloc(sizeof(t_part));
// 	if (!part)
// 		error_exit("ft_create_part: t_part malloc error", data);
//     if (data->status != 0) //skip the opening quote
//         data->cur++;
//     part_len = ft_part_len(data->line, data->cur, data->status);
//     if (part_len == -1 && data->status == 1)
//         error_exit("single quote not closed", data);
//     if (part_len == -1 && data->status == 2)
//         error_exit("double quote not closed", data);
//     part->str = ft_substr(data->line, data->cur, part_len);
//     if (!part->str)
//         error_exit("ft_create_part: part->str malloc error", data);
//     part->status = data->status;
// 	new = ft_lstnew(part);
// 	if (!new)
// 		error_exit("ft_create_part: t_list for t_part malloc error", data);
// 	ft_lstadd_back(&data->part_begin, new);
//     data->cur += part_len; //updating the current index to the end of the part
//     if (data->status != 0) //skip the closing quote
//         data->cur++;
//     data->status = 0;
// }

// void	create_word(t_data *data)
// {
// 	data->token = ft_new_word_token(data);
// 	ft_lstadd_back_token(&data->token_begin, data->token);
// 	data->building_word = 0;
// }
// //to adapt to post-expansion. Need only to loop on the parts then
// //to create the word, which is an argv[i] here or a redirection target/name
// t_data	lexer(char *line)
// {
// 	t_data	data;

// 	init_data(&data, line);

//     while(data.line[data.cur])
//     {
//         jump_spaces(&data);

//         while (data.line[data.cur] && !is_meta_char(data.line[data.cur]))
//         {
//             data.building_word = 1;
//             if (data.line[data.cur] == '\'')
//                 data.status = 1;
//             else if (data.line[data.cur] == '"')
//                 data.status = 2;
//             ft_create_part(&data);
//         }
// 		if (data.building_word)
// 			create_word(&data);
// 		if (data.line[data.cur] && data.line[data.cur] != ' ')
// 			create_token_operator(&data);
//     }
//     return (data);
// }

// char	*ft_partjoin(t_data *data)
// {
// 	char	*string;
// 	char	*tmp;
// 	t_list	*current;

// 	tmp = NULL;
// 	string = malloc(sizeof(char));
// 	if (!string)
// 		error_exit("ft_new_word_token: string malloc error", data);
// 	string[0] = '\0';
// 	current = data->part_begin;
// 	while (current)
// 	{
// 		tmp = ft_strjoin(string, ((t_part *)(current->content))->str);
// 		if (!tmp)
// 		{
// 			free(string);
// 			error_exit("strjoin error", data);
// 		}
// 		free(string);
// 		string = tmp;
// 		current = current->next;
// 	}
// 	return (string);
// }
