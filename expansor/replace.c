/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   replace.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/07 14:46:27 by emiro-co          #+#    #+#             */
/*   Updated: 2024/02/02 10:29:11 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_expand_var(char *arg, int i, t_item *item)
{
	int		j;
	char	*name;
	char	*value;
	char	*temp;

	j = i + 1;
	while (arg[j] && (ft_isalnum(arg[j]) || arg[j] == '_' || arg[j] == '?'))
		j++;
	name = ft_substr(arg, i + 1, j - (i + 1));
	value = get_var_value(name, item);
	free(name);
	name = ft_substr(arg, 0, i);
	temp = ft_strjoin(name, value);
	free (name);
	name = ft_substr(arg, j, ft_strlen(arg) - j);
	free(arg);
	arg = ft_strjoin(temp, name);
	free(temp);
	free(name);
	free(value);
	return (arg);
}

char	*expand_one(char *arg, t_item *item, int flag)
{
	int		i;

	i = 0;
	while (arg[i])
	{
		if (arg[i] == '$' && flag != SIMQ)
		{
			arg = ft_expand_var(arg, i, item);
			i = 0;
		}
		i++;
	}
	return (arg);
}

char	*remove_quotes(t_item *item, char *str)
{
	int		i;
	int		j;
	int		flag;
	char	*new;
	char	*temp;

	i = 0;
	j = 0;
	new = NULL;
	flag = str[i];
	while (str[i])
	{
		flag = str[i];
		i += (flag == 39 || flag == 34);
		j = i;
		while (str[j] && ft_check(ft_select_break(flag), str[j]) == 0)
			j++;
		temp = ft_substr(str, i, j - i);
		new = join_exp(new, expand_one(temp, item, flag));
		i = j;
		i += (flag == 39 || flag == 34);
	}
	return (new);
}

void	ft_expand_redirs(t_redir *reds, t_item *item)
{
	char	*filename;

	while (reds)
	{
		filename = remove_quotes(item, reds->fname);
		free(reds->fname);
		reds->fname = filename;
		reds = reds->next;
	}
}

void	ft_expansor(t_cmd *cmds, t_item *item)
{
	int		i;
	char	**new;
	t_cmd	*aux;

	aux = cmds;
	while (aux)
	{
		i = 0;
		new = my_malloc(sizeof(char *) * ft_splitlen(aux->args) + 1);
		while (aux->args[i])
		{
			new[i] = remove_quotes(item, aux->args[i]);
			i++;
		}
		new[i] = NULL;
		ft_free_split(aux->args);
		aux->args = new;
		ft_expand_redirs(aux->redir, item);
		aux = aux->next;
	}
}
