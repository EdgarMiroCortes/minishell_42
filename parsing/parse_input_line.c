/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input_line.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/06 18:18:49 by alcaball          #+#    #+#             */
/*   Updated: 2024/01/27 15:31:51 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_unclosed_quotes(char *line)
{
	int		i;
	int		com;
	char	type;

	i = 0;
	com = 0;
	type = 0;
	while (line[i])
	{
		if (type == 0 && (line[i] == 39 || line[i] == 34))
			type = line[i];
		if (line[i] == type)
			com++;
		if (com % 2 == 0)
		{
			type = 0;
			com = 0;
		}
		i++;
	}
	if (com % 2 != 0)
		return (ft_error_msg(1, "unclosed quotes"), -1);
	return (1);
}

//checks if there are "&;*" (outside of a sentence), returns -1 if err, 1 if ok
int	check_forbidden(char *line)
{
	int	i;
	int	quotes;

	i = 0;
	quotes = 0;
	while (line[i] != 0)
	{
		if (line[i] == 34)
			quotes++;
		if (quotes % 2 == 0 && (line[i] == '&' || \
			line[i] == ';' || line[i] == '*'))
		{
			ft_error_msg(1, "forbidden metacharacters, this is not bonus!");
			return (-1);
		}
		i++;
	}
	return (0);
}

int	empty_line(char *line)
{
	int	i;

	i = 0;
	if (line == NULL)
		return (-1);
	if (line[0] == 0)
		return (-1);
	while (line[i] == ' ')
		i++;
	if (line[i] == 0)
		return (-1);
	return (0);
}

int	parse_line(char *line, int *code)
{
	if (empty_line(line) == -1)
	{
		*code = 1;
		return (-1);
	}
	if (check_forbidden(line) == -1)
	{
		*code = 1;
		return (-1);
	}
	if (check_unclosed_quotes(line) == -1)
	{
		*code = 1;
		return (-1);
	}
	return (1);
}
