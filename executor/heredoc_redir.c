/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_redir.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/03 12:09:44 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/01 14:57:11 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	open_heredocs(t_cmd *cmd, t_item *vars)
{
	t_redir	*head;
	char	*index;
	char	*file;
	int		count;

	count = 0;
	while (cmd)
	{
		head = cmd->redir;
		while (head)
		{
			if (head->type == HERE_DOC)
			{
				index = ft_itoa(count);
				file = ft_strjoin("/tmp/heredoc", index);
				free(index);
				write_heredoc(head->fname, file, vars);
				head->fname = file;
				count++;
			}
			head = head->next;
		}
		cmd = cmd->next;
	}
}

char	*hd_expansor(char *arg, t_item *item)
{
	int		i;

	i = 0;
	while (arg[i])
	{
		if (arg[i] == '$')
		{
			arg = ft_expand_var(arg, i, item);
			i = 0;
		}
		i++;
	}
	return (arg);
}

int	write_heredoc(char *eof, char *fname, t_item *vars)
{
	char	*line;
	int		tmpfd;

	line = NULL;
	tmpfd = open(fname, O_WRONLY | O_CREAT | O_TRUNC, 0666);
	if (tmpfd < 0)
		return (ft_error_msg(1, "error opening heredoc"), 1);
	while (1)
	{
		line = readline("> ");
		if (line == NULL)
			break ;
		if (ft_strncmp(eof, line, ft_strlen(eof) + 1) == 0)
			break ;
		line = hd_expansor(line, vars);
		ft_putendl_fd(line, tmpfd);
		free(line);
	}
	free(line);
	free(eof);
	close (tmpfd);
	return (0);
}
