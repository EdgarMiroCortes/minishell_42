/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_built.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/08 18:41:11 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/01 11:14:57 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

long long	ft_exit_atol(char *str)
{
	int			i;
	long long	numb;
	int			flag;

	i = 0;
	numb = 0;
	flag = 1;
	if (str[0] == 43 || str[0] == 45)
		flag = -2 * (str[0] == 45) + 1;
	i += (str[i] == 43 || str[i] == 45);
	if (str[i] < 48 || str[i] > 57)
		return (ft_error_msg(255, str));
	while (str[i] >= 48 && str[i] <= 57)
	{
		numb = (numb * 10 + (str[i] - 48));
		i++;
	}
	if (str[i] != 0)
		return (ft_error_msg(255, str));
	return (numb * flag);
}

int	exec_exit(t_cmd *cmd)
{
	long long	code;
	int			i;

	i = 0;
	ft_printf("exit\n");
	if (!cmd->args[1])
		exit (0);
	if (cmd->args[2])
		return (ft_error_msg(1, "exit: too many arguments") * 0 + 1);
	while (cmd->args[1][i] == '0')
		i++;
	if (ft_strncmp(&cmd->args[1][i], "9223372036854775807", 20) > 0 || \
		ft_strlen(&cmd->args[1][i]) > 19)
		exit (ft_error_msg(255, cmd->args[1]));
	code = ft_exit_atol(cmd->args[1]);
	free_cmd_list(cmd);
	exit (code);
	return (0);
}
