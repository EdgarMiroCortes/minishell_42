/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_built.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 00:34:01 by emiro-co          #+#    #+#             */
/*   Updated: 2024/01/26 14:16:07 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_unset_var(char *arg, t_item *item)
{
	t_item	*aux;

	if (ft_strncmp(arg, "?", 2) == 0)
		return ;
	aux = item;
	while (item->next)
	{
		if (ft_strncmp(arg, aux->name, ft_strlen(arg)) == 0)
		{
			item->next = aux->next;
			free(aux->name);
			free(aux->content);
			free(aux);
			aux = NULL;
			return ;
		}
		item = aux;
		aux = aux->next;
	}
}

int	ft_unset(char **arg, t_item *item)
{
	int	i;

	i = 1;
	while (arg[i])
	{
		if (check_is_dir(arg[i]) == IS_DIRECTORY)
		{
			ft_error_msg(727, arg[i]);
			return (1);
		}
		ft_unset_var(arg[i], item);
		i++;
	}
	return (0);
}
