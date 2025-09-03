/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_executor.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/10 12:35:59 by alcaball          #+#    #+#             */
/*   Updated: 2024/01/26 12:54:21 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_is_builtin(char *cmd)
{
	if (cmd == NULL)
		return (-1);
	if (ft_strncmp("cd", cmd, 3) == 0)
		return (CD);
	else if (ft_strncmp("pwd", cmd, 4) == 0)
		return (PWD);
	else if (ft_strncmp("exit", cmd, 5) == 0)
		return (EXIT);
	else if (ft_strncmp("echo", cmd, 5) == 0)
		return (ECHO);
	else if (ft_strncmp("export", cmd, 7) == 0)
		return (EXPORT);
	else if (ft_strncmp("unset", cmd, 6) == 0)
		return (UNSET);
	else if (ft_strncmp("env", cmd, 4) == 0)
		return (ENV);
	else
		return (-1);
}

int	exec_builtins(t_cmd *cmd, t_item *vars)
{
	int	type;

	type = check_is_builtin(cmd->args[0]);
	if (type == CD)
		return (exec_cd(cmd, vars));
	if (type == PWD)
		return (exec_pwd());
	if (type == EXIT)
		return (exec_exit(cmd));
	if (type == ECHO)
		return (exec_echo(cmd));
	if (type == ENV)
		return (print_env(vars));
	if (type == UNSET)
		return (ft_unset(cmd->args, vars));
	if (type == EXPORT)
		return (ft_export(cmd->args, vars));
	return (-1);
}

int	exec_one_builtin(t_cmd *cmd, int *stdtmp, t_item *vars)
{
	int		type;
	int		fd_out;
	t_redir	*aux;

	type = check_is_builtin(cmd->args[0]);
	open_cmd_redirs(cmd->redir);
	aux = cmd->redir;
	while (aux)
	{
		if (aux->perm != PERM_OK)
		{
			vars->retvalue = ft_error_msg(aux->perm, aux->fname);
			duptemp(stdtmp, OUT);
			return (vars->retvalue);
		}
		aux = aux->next;
	}
	fd_out = find_last_redir(cmd->redir, OUT);
	if (fd_out > 0 && (type != EXIT && type != CD))
		dup2(fd_out, STDOUT_FILENO);
	vars->retvalue = exec_builtins(cmd, vars);
	duptemp(stdtmp, OUT);
	init_signals(NORMAL);
	return (vars->retvalue);
}
