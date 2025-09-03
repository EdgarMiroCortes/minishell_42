/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/07 12:38:52 by emiro-co          #+#    #+#             */
/*   Updated: 2024/02/05 13:27:08 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

//mallocs el valor de una env variable
char	*get_var_value(char *name, t_item *vars)
{
	while (vars)
	{
		if (!vars->name)
			return (ft_strdup(""));
		if (ft_strncmp(vars->name, name, ft_strlen(name)) == 0 && vars->content)
			return (ft_strdup(vars->content));
		vars = vars->next;
	}
	return (ft_strdup(""));
}

t_item	*init_env(char **env)
{
	int		i;
	t_item	*item;
	t_item	*head;

	head = my_malloc(sizeof(t_item));
	item = my_malloc(sizeof(t_item));
	head->next = item;
	head->name = ft_strdup("?");
	head->retvalue = 0;
	head->content = ft_itoa(head->retvalue);
	i = 0;
	if (env[0] == NULL)
		init_shlvl(item);
	while (env[i])
	{
		init_item(env[i], item);
		if (env[i + 1] == NULL)
			break ;
		item->next = my_malloc(sizeof(t_item));
		item = item->next;
		i++;
	}
	item->next = NULL;
	return (head);
}

void	init_item(char *str, t_item *item)
{
	int		i;
	int		lvl;

	i = 0;
	while (str[i] != '=' && str[i] != '\0')
		i++;
	if (str[i] == '\0')
		return ;
	item->is_env = 1;
	item->name = ft_substr(str, 0, i);
	if (ft_strncmp(item->name, "SHLVL", 6) == 0)
	{
		lvl = ft_atoi(&str[i + 1]) + 1;
		if (lvl > 100)
			lvl = 1;
		item->content = ft_itoa(lvl);
	}
	else
		item->content = ft_substr(str, i + 1, ft_strlen(str) - i);
}

char	**transform_env(t_item *item)
{
	char	**new;
	int		i;
	char	*tmp;
	int		size;

	i = 0;
	size = lstsize(item);
	new = my_malloc(sizeof(char *) * (size));
	while (item)
	{
		if (item->is_env)
		{
			tmp = ft_strjoin(item->name, "=");
			new[i] = ft_strjoin(tmp, item->content);
			free (tmp);
			i++;
		}
		item = item->next;
	}
	new[i] = NULL;
	return (new);
}

int	lstsize(t_item *item)
{
	int	i;

	i = 0;
	if (!item)
		return (0);
	while (item)
	{
		if (item->is_env)
			i++;
		item = item->next;
	}
	return (i);
}
