/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_messages.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: albert <albert@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/17 18:25:57 by alcaball          #+#    #+#             */
/*   Updated: 2024/01/31 23:44:46 by albert           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_free_split(char **split)
{
	int	i;

	i = 0;
	while (split && split[i] != NULL)
	{
		free(split[i]);
		split[i] = NULL;
		i++;
	}
	if (split)
		free(split);
	split = NULL;
	return ;
}

int	custom_error_msg(int code, char *msg)
{
	if (msg)
		ft_putstr_fd(msg, 2);
	if (code == 126)
	{
		ft_putendl_fd(": Permission Denied", 2);
		return (code);
	}
	else if (code == 127)
	{
		ft_putendl_fd(": command not found", 2);
		return (code);
	}
	else if (code == FILE_NOT_FND)
		ft_putendl_fd(": No such file or directory", 2);
	else if (code == PERM_DEN_FILE)
		ft_putendl_fd(": Permission denied", 2);
	else if (code == IS_DIRECTORY)
		ft_putendl_fd(": Is a directory", 2);
	else if (code == 255)
		ft_putendl_fd(": Numeric argument required", 2);
	else if (code == 727)
		ft_putendl_fd(": not a valid identifier", 2);
	return (1);
}

int	ft_error_msg(int code, char *msg)
{
	ft_putstr_fd("MSHELL: ", 2);
	if (code == 400 || code == 401 || code == 500 || code == 126 || \
		code == 127 || code == 255 || code == 727)
		return (custom_error_msg(code, msg));
	else if (!msg)
		perror(" ");
	else
		perror(msg);
	return (code);
}
