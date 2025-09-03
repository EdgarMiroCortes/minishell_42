/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_token_lists.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/16 18:01:07 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/02 10:20:27 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	parse_input_list(t_token *list)
{
	if (list == NULL)
		return (-1);
	if (list->type == PIPE)
		return (-1);
	while (list)
	{
		if (list->type >= INFILE && list->type <= HERE_DOC)
		{
			if (!list->next)
				return (-1);
			else if (list->next->type != ARCHIVO && list->next->type != CMD)
				return (-1);
		}
		if (list->type == PIPE)
		{
			if (!list->next)
				return (-1);
			else if (list->next && list->next->type == PIPE)
				return (-1);
		}
		list = list->next;
	}
	return (0);
}

static int	find_separator(char *c)
{
	if (*c == 0)
		return (0);
	if (*c == '|')
		return (PIPE);
	else if (*c == '>')
	{
		if (*(++c) == '>')
			return (OUT_APP);
		return (OUTFILE);
	}
	else if (*c == '<')
	{
		if (*(++c) == '<')
			return (HERE_DOC);
		return (INFILE);
	}
	return (0);
}

int	cut_separator(t_token *node, char *input, int sep, int i)
{
	int	j;

	j = i;
	node->type = CMD;
	while (input[i] == ' ')
		i++;
	if (sep != 0)
	{
		i += 1 + (sep == HERE_DOC || sep == OUT_APP);
		while (input[i] == ' ')
			i++;
		node->type = sep;
	}
	else
		i = ft_search_split(input, i);
	node->content = ft_substr(input, j, i - j);
	while (input[i] == ' ')
		i++;
	return (i);
}

t_token	*create_input_list(char *input, int *code)
{
	t_token	*tokens;
	t_token	*head;
	int		i;
	t_type	sep;

	i = 0;
	tokens = my_malloc(sizeof(t_token));
	head = tokens;
	while (input[i] != 0)
	{
		sep = find_separator(&input[i]);
		i = cut_separator(tokens, input, sep, i);
		if (input[i] == 0)
			break ;
		tokens->next = malloc(sizeof(t_token));
		tokens = tokens->next;
	}
	tokens->next = NULL;
	if (parse_input_list(head) == -1)
	{
		*code = ft_error_msg(258, "syntax error near unexpected token");
		return (NULL);
	}
	tag_files(head);
	return (head);
}
