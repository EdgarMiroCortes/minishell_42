/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_built.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/24 20:35:30 by emiro-co          #+#    #+#             */
/*   Updated: 2024/02/02 10:57:47 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_print_export(t_item *item)
{
	if (item == NULL)
		return (0);
	while (item)
	{
		if (strncmp("?", item->name, 2) == 0)
			item = item->next;
		if (item->content)
			ft_printf("declare -x %s=\"%s\"\n", item->name, item->content);
		else
			ft_printf("declare -x %s\n", item->name);
		item = item->next;
	}
	return (0);
}

int	ft_add_export_simple(char *name, t_item *item)
{
	t_item	*new;
	t_item	*head;

	head = item;
	while (head)
	{
		if (ft_strncmp(name, head->name, ft_strlen(name)) == 0)
		{
			free(name);
			return (0);
		}
		head = head->next;
	}
	new = my_malloc(sizeof(t_item));
	new->name = name;
	new->content = NULL;
	new->is_env = 0;
	new->next = NULL;
	while (item && item->next)
		item = item->next;
	item->next = new;
	return (0);
}

void	ft_add_export_complete(char *name, char *value, t_item *item)
{
	t_item	*new;
	t_item	*head;

	head = item;
	while (head)
	{
		if (ft_strncmp(name, head->name, ft_strlen(name)) == 0)
		{
			if (head->content)
				free(head->content);
			free(name);
			head->content = value;
			head->is_env = 1;
			return ;
		}
		head = head->next;
	}
	new = my_malloc(sizeof(t_item));
	new->name = name;
	new->content = value;
	new->is_env = 1;
	new->next = NULL;
	while (item && item->next)
		item = item->next;
	item->next = new;
}

int	ft_add_export(char **arg, t_item *item)
{
	int		i;
	char	*name;
	char	*value;
	int		j;

	i = 1;
	while (arg[i])
	{
		j = 0;
		if (arg[i] && !ft_isalpha(arg[i][j]))
			return (ft_error_msg(727, arg[i]));
		while (arg[i][j] && arg[i][j] != '=')
			j++;
		name = ft_substr(arg[i], 0, j);
		j++;
		if (arg[i][j - 1] == 0)
			ft_add_export_simple(name, item);
		else
		{
			value = ft_strdup(&arg[i][j]);
			ft_add_export_complete(name, value, item);
		}
		i++;
	}
	return (0);
}

int	ft_export(char **arg, t_item *item)
{
	if (arg[1])
		return (ft_add_export(arg, item));
	return (ft_print_export(item));
}
