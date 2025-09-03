/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   changedir.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/07 13:44:51 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/04 11:29:16 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	update_pwd_vars(t_item *vars)
{
	char	*oldpwd;

	oldpwd = get_var_value("PWD", vars);
	while (vars->next)
	{
		if (strncmp("OLDPWD", vars->name, 7) == 0)
		{
			free(vars->content);
			vars->content = oldpwd;
		}
		if (strncmp("PWD", vars->name, 4) == 0)
		{
			free(vars->content);
			vars->content = getcwd(NULL, 0);
			if (vars->content == NULL)
				vars->content = ft_strdup("");
		}
		vars = vars->next;
	}
}

int	exec_cd(t_cmd *cmd, t_item *vars)
{
	char	*newdir;

	if (!cmd->args[1])
		newdir = get_var_value("HOME", vars);
	else if (cmd->args[1][0] == 0)
		return (0);
	else if (ft_strncmp(cmd->args[1], "~", 2) == 0)
		newdir = get_var_value("HOME", vars);
	else if (ft_strncmp(cmd->args[1], "-", 2) == 0)
		newdir = get_var_value("OLDPWD", vars);
	else
		newdir = ft_strdup(cmd->args[1]);
	if (newdir == NULL || chdir(newdir))
	{
		ft_error_msg(errno, newdir);
		if (newdir)
			free(newdir);
		return (1);
	}
	update_pwd_vars(vars);
	free(newdir);
	return (0);
}

int	exec_pwd(void)
{
	char	*wd;

	wd = getcwd(NULL, 0);
	ft_printf("%s\n", wd);
	free(wd);
	return (0);
}
