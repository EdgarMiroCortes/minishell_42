/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 12:10:16 by alcaball          #+#    #+#             */
/*   Updated: 2024/01/17 16:20:08 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	**check_path_var(char **envp)
{
	int		i;
	int		j;
	char	**paths;
	char	*environment;

	i = 0;
	j = 0;
	while (envp[i] != NULL)
	{
		if (ft_strnstr(envp[i], "PATH", 4) != NULL)
			j = i;
		i++;
	}
	environment = ft_substr(envp[j], 5, ft_strlen(envp[j]) - 5);
	if (environment == NULL)
		return (NULL);
	paths = ft_split(environment, ':');
	free(environment);
	return (paths);
}

char	*parse_comms(char *cmd, char **paths)
{
	int		i;
	char	*ret;
	char	*temp;

	i = 0;
	if (cmd == NULL || paths == NULL)
		return (NULL);
	if (access(cmd, X_OK) == 0)
		return (cmd);
	if (cmd[0] == '.')
		return (cmd);
	while (paths[i] != NULL)
	{
		temp = ft_strjoin(paths[i], "/");
		ret = ft_strjoin(temp, cmd);
		free (temp);
		if (access(ret, X_OK) == 0)
			return (ret);
		i++;
		free(ret);
	}
	ret = NULL;
	ft_free_split(paths);
	return (NULL);
}
