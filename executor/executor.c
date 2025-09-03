/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/07 11:58:33 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/02 10:32:12 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

//counts the number of commands tokens
static int	get_cmd_count(t_cmd *list)
{
	int	count;

	count = 0;
	while (list != NULL)
	{
		count++;
		list = list->next;
	}
	return (count);
}

void	duptemp(int *stdtmp, int flag)
{
	if (flag == IN)
	{
		stdtmp[1] = dup(STDOUT_FILENO);
		stdtmp[0] = dup(STDIN_FILENO);
	}
	if (flag == OUT)
	{
		dup2(stdtmp[0], STDIN_FILENO);
		dup2(stdtmp[1], STDOUT_FILENO);
		close(stdtmp[0]);
		close(stdtmp[1]);
	}
}

int	command_loop(t_cmd *cmd, t_item *vars, pid_t *sig)
{
	int	pipes[2];
	int	i;
	int	cmdcont;

	i = 0;
	cmdcont = get_cmd_count(cmd);
	while (i < cmdcont)
	{
		pipe(pipes);
		sig[i] = fork();
		if (sig[i] < 0)
			return (ft_error_msg(1, "fork error"));
		else if (sig[i] == 0)
			child_process(cmd, vars, pipes);
		dup2(pipes[0], STDIN_FILENO);
		close (pipes[1]);
		close (pipes[0]);
		cmd = cmd->next;
		i++;
	}
	return (0);
}

int	get_exit_status(int status)
{
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGINT)
		{
			ft_printf("\n");
			return (130);
		}
		else if (WTERMSIG(status) == SIGQUIT)
		{
			ft_printf("Quit: 3\n");
			return (131);
		}
	}
	return (0);
}

//creates the forks and pipes
int	execute_commands(t_cmd *list, t_item *vars)
{
	pid_t	*sig;
	int		i;
	int		status;
	int		cmd_cont;
	int		stdtmp[2];

	open_heredocs(list, vars);
	signal(SIGINT, SIG_IGN);
	cmd_cont = get_cmd_count(list);
	duptemp(stdtmp, IN);
	if (cmd_cont == 1 && check_is_builtin(list->args[0]) != -1)
		return (exec_one_builtin(list, stdtmp, vars));
	sig = my_malloc(sizeof(pid_t) * cmd_cont);
	command_loop(list, vars, sig);
	i = 0;
	while (i < cmd_cont)
		waitpid (sig[i++], &status, 0);
	free(sig);
	duptemp(stdtmp, OUT);
	vars->retvalue = get_exit_status(status);
	init_signals(NORMAL);
	return (0);
}
