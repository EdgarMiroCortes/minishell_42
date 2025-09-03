/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_files.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 12:05:10 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/01 10:44:15 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_is_dir(char *fname)
{
	struct stat	info;
	int			i;

	i = 0;
	if (fname == NULL)
		return (1);
	lstat(fname, &info);
	while (fname[i] != 0)
	{
		if (fname[i] == '/' && S_ISDIR(info.st_mode))
			return (IS_DIRECTORY);
		if (fname[i] == '/' && access(fname, F_OK) != 0)
			return (FILE_NOT_FND);
		i++;
	}
	if (access(fname, F_OK) == 0 && S_ISDIR(info.st_mode))
		return (CMD_NOT_FND);
	return (1);
}

int	check_file_permissions(char *fname, int type)
{
	if (check_is_dir(fname) == IS_DIRECTORY)
		return (IS_DIRECTORY);
	if (access(fname, F_OK) < 0)
		return (FILE_NOT_FND);
	if ((type == OUTFILE || type == OUT_APP) && access(fname, W_OK))
		return (PERM_DEN_FILE);
	if (type == INFILE && access(fname, R_OK))
		return (PERM_DEN_FILE);
	return (PERM_OK);
}

void	open_cmd_redirs(t_redir *head)
{
	while (head)
	{
		if (head->type == OUTFILE)
			head->fd = open(head->fname, O_RDWR | O_TRUNC | O_CREAT, 0644);
		else if (head->type == OUT_APP)
			head->fd = open(head->fname, O_RDWR | O_CREAT | O_APPEND, 0644);
		else if (head->type == INFILE)
			head->fd = open(head->fname, O_RDONLY);
		else if (head->type == HERE_DOC)
			head->fd = open(head->fname, O_RDONLY);
		head->perm = check_file_permissions(head->fname, head->type);
		head = head->next;
	}
}

void	close_fds(t_redir *redir)
{
	while (redir)
	{
		close(redir->fd);
		if (redir->type == HERE_DOC)
			unlink (redir->fname);
		redir = redir->next;
	}
}

int	find_last_redir(t_redir *redir, int flag)
{
	int	red;

	red = -1;
	while (redir)
	{
		if (flag == IN && (redir->type == INFILE || redir->type == HERE_DOC))
			red = redir->fd;
		else if (flag == OUT && (redir->type == OUTFILE || \
			redir->type == OUT_APP))
			red = redir->fd;
		redir = redir->next;
	}
	return (red);
}
