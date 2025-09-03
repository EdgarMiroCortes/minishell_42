/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_built.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/16 18:50:17 by alcaball          #+#    #+#             */
/*   Updated: 2024/01/26 12:52:07 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	print_env(t_item *item)
{
	if (item == NULL)
		return (0);
	while (item)
	{
		if (strncmp("?", item->name, 2) == 0)
			item = item->next;
		if (item->is_env == 1)
			ft_printf("%s=%s\n", item->name, item->content);
		item = item->next;
	}
	return (0);
}
