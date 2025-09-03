/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/10 19:33:17 by alcaball          #+#    #+#             */
/*   Updated: 2024/01/20 11:46:53 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	echo_option(char *str)
{
	int	i;

	i = 1;
	if (str[0] != '-')
		return (0);
	if (str[1] != 'n')
		return (0);
	while (str[i] && str[i] == 'n')
		i++;
	if (str[i] == 0)
		return (1);
	return (0);
}

int	exec_echo(t_cmd *cmd)
{
	int	option;
	int	i;

	if (!cmd->args[1])
		return (write(1, "\n", 1), 0);
	option = echo_option(cmd->args[1]);
	i = 1;
	while (cmd->args[i] && echo_option(cmd->args[i]))
		i++;
	while (cmd->args[i])
	{
		ft_putstr_fd(cmd->args[i], STDOUT_FILENO);
		if (cmd->args[i + 1])
			write(STDOUT_FILENO, " ", 1);
		i++;
	}
	if (option == 0)
		write (STDOUT_FILENO, "\n", 1);
	return (0);
}
