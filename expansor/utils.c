/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/26 19:49:54 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/02 10:24:59 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_select_break(int ascii)
{
	if (ascii == SIMQ)
		return ("\'");
	if (ascii == DOBQ)
		return ("\"");
	return ("\'\"\0");
}

int	ft_check(char *str, char c)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

int	ft_splitlen(char **spl)
{
	int	i;

	i = 0;
	if (!spl)
		return (0);
	while (spl[i] != NULL)
		i++;
	return (i);
}

char	*join_exp(char *s1, char *s2)
{
	int		len;
	char	*buf;
	int		i;
	int		j;

	if (!s1)
		return (ft_strdup_gnl(s2));
	len = ft_strlen_gnl(s1, 1) + ft_strlen_gnl(s2, 1);
	buf = my_malloc(sizeof(char) * (len + 1));
	if (buf == NULL)
	{
		free(s1);
		free(s2);
		return (NULL);
	}
	i = -1;
	while (s1[++i])
		buf[i] = s1[i];
	j = -1;
	while (s2[++j])
		buf[j + i] = s2[j];
	buf[i + j] = '\0';
	free(s1);
	free(s2);
	return (buf);
}

void	init_shlvl(t_item *item)
{
	item->is_env = 1;
	item->name = ft_strdup("SHLVL");
	item->content = ft_itoa(1);
}
