/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/22 17:22:08 by alcaball          #+#    #+#             */
/*   Updated: 2024/01/22 17:56:01 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sig_handler(int signal)
{
	if (signal == SIGINT)
	{
		printf("\n");
		rl_replace_line("", 1);
		rl_on_new_line();
		rl_redisplay();
	}
}

void	sig_handler_child(int signum)
{
	if (signum == SIGINT)
		ft_printf("\n");
}

void	init_signals(int type)
{
	if (type == NORMAL)
		signal(SIGINT, sig_handler);
	else if (type == PROCESS)
		signal(SIGINT, sig_handler_child);
	signal(SIGQUIT, sig_handler);
}
