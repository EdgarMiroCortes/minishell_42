/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_cmd_args.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/22 10:55:41 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/05 12:57:51 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	**ftfree_args(char **s)
{
	size_t	i;

	i = 0;
	while (s[i])
		free(s[i++]);
	free(s);
	return (NULL);
}

static size_t	ft_count_splits(char const *s)
{
	size_t	i;
	int		count;
	int		quot;

	i = 0;
	quot = 0;
	count = 0;
	if (!s)
		return (0);
	if (s[0] && s[0] != 32)
		count++;
	while (s[i] != '\0')
	{
		if (s[i] == 34)
			quot++;
		if (quot % 2 == 0)
			if (i > 0 && s[i] != 32 && s[i - 1] == 32)
				count++;
		i++;
	}
	count += quot / 2;
	return (count);
}

size_t	ft_search_split(char const *s, size_t i)
{
	int	q;

	q = 0;
	while (s[i])
	{
		if ((s[i] == DOBQ || s[i] == SIMQ) && q == 0)
		{
			q = s[i];
			i++;
		}
		if (s[i] == q)
			q = 0;
		if ((s[i] == 32 || s[i] == '<' || s[i] == '>' || s[i] == '|') && q == 0)
			return (i);
		i++;
	}
	return (i);
}

char	**ft_split_args(char const *s)
{
	size_t	i;
	size_t	j;
	size_t	end;
	char	**ret;

	i = 0;
	j = 0;
	if (s == NULL)
		return (NULL);
	ret = my_malloc(sizeof(char *) * (ft_count_splits(s) + 1));
	while (s[i])
	{
		if ((i > 0 && s[i] != 32 && s[i - 1] == 32) || (i == 0 && s[i] != 32))
		{
			end = ft_search_split(s, i);
			ret[j] = ft_substr(s, i, end - i);
			j++;
			i = end - 1;
		}
		i++;
	}
	ret[j] = NULL;
	return (ret);
}

void	separate_args(t_cmd *cmds)
{
	while (cmds)
	{
		cmds->args = ft_split_args(cmds->cont);
		cmds = cmds->next;
	}
}
