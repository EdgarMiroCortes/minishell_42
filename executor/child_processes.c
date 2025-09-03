/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_processes.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/06 18:16:53 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/05 13:05:43 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_cmd_permissions(char *cmdpath, char *name)
{
	if (check_is_dir(name) == IS_DIRECTORY)
		return (IS_DIRECTORY);
	if (check_is_dir(name) == FILE_NOT_FND)
		return (FILE_NOT_FND);
	if (check_is_dir(name) == CMD_NOT_FND)
		return (CMD_NOT_FND);
	if (check_is_builtin(name) != -1)
		return (PERM_OK);
	if (cmdpath == NULL)
		return (CMD_NOT_FND);
	if (access(cmdpath, F_OK) < 0)
		return (CMD_NOT_FND);
	if (access(cmdpath, X_OK) < 0)
		return (PERM_DEN_CMD);
	return (PERM_OK);
}

void	error_exit(t_cmd *cmd)
{
	t_redir	*red;

	red = cmd->redir;
	while (red)
	{
		if (red->perm == FILE_NOT_FND)
			exit (ft_error_msg(400, red->fname));
		if (red->perm == PERM_DEN_FILE)
			exit (ft_error_msg(401, red->fname));
		if (red->perm == IS_DIRECTORY)
			exit(ft_error_msg(IS_DIRECTORY, red->fname));
		red = red->next;
	}
	if (empty_line(cmd->args[0]) == -1)
		exit (ft_error_msg(127, cmd->args[0]));
	if (cmd->perm == CMD_NOT_FND && cmd->args[0] != NULL)
		exit (ft_error_msg(127, cmd->args[0]));
	if (cmd->perm == PERM_DEN_CMD)
		exit(ft_error_msg(126, cmd->args[0]));
	if (cmd->perm == IS_DIRECTORY)
		exit(ft_error_msg(IS_DIRECTORY, cmd->args[0]));
	if (cmd->perm == FILE_NOT_FND)
		exit(ft_error_msg(FILE_NOT_FND, cmd->args[0]));
	if (cmd->args[0] == NULL)
		exit(0);
}

void	child_process(t_cmd *cmd, t_item *vars, int *pipes)
{
	int		fd_out;
	int		fd_in;
	char	**env;

	init_signals(PROCESS);
	env = transform_env(vars);
	cmd->path = parse_comms(cmd->args[0], check_path_var(env));
	cmd->perm = check_cmd_permissions(cmd->path, cmd->args[0]);
	open_cmd_redirs(cmd->redir);
	error_exit(cmd);
	fd_out = find_last_redir(cmd->redir, OUT);
	fd_in = find_last_redir(cmd->redir, IN);
	if (fd_in > 0)
		dup2(fd_in, STDIN_FILENO);
	if (fd_out > 0)
		dup2(fd_out, STDOUT_FILENO);
	else if (fd_out < 0 && cmd->next != NULL)
		dup2(pipes[1], STDOUT_FILENO);
	close (pipes[0]);
	close_fds(cmd->redir);
	if (check_is_builtin(cmd->args[0]) != -1)
		exit (exec_builtins(cmd, vars));
	if (execve(cmd->path, cmd->args, env) < 0)
		exit(ft_error_msg(errno, cmd->args[0]));
}
