/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tag_contents.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/25 19:41:14 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/02 10:21:19 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*get_file_name(char *str, int flag)
{
	int		i;
	char	*ret;

	ret = NULL;
	i = 0;
	i = ft_search_split(str, i);
	if (flag == ARCHIVO)
		ret = ft_substr(str, 0, i);
	else if (flag == CMD)
	{
		ret = ft_substr(str, i + 1, ft_strlen(str) - i);
		free(str);
	}
	return (ret);
}

void	tag_files(t_token *list)
{
	char	*strtmp;
	t_token	*file;

	while (list != NULL)
	{
		if (list->type >= INFILE && list->type <= HERE_DOC)
		{
			file = my_malloc(sizeof(*file));
			file->type = ARCHIVO;
			file->next = list->next;
			strtmp = ft_strdup(list->next->content);
			free(list->next->content);
			list->next = file;
			list = list->next;
			list->content = get_file_name(strtmp, ARCHIVO);
			list = list->next;
			if (!list)
				return ;
			list->content = get_file_name(strtmp, CMD);
		}
		list = list->next;
	}
}
