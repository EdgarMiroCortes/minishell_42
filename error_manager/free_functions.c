/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_functions.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/17 16:11:24 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/01 11:53:04 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_env(t_item *vars)
{
	t_item	*next;

	next = vars->next;
	while (next)
	{
		free(vars->name);
		free(vars->content);
		free(vars);
		vars = next;
		next = next->next;
	}
	free(vars->name);
	free(vars->content);
	free(vars);
	vars = NULL;
}

void	free_token_list(t_token *list)
{
	t_token	*next;

	next = list->next;
	while (next)
	{
		free(list->content);
		free(list);
		list = next;
		next = next->next;
	}
	free(list->content);
	free(list);
	list = NULL;
	return ;
}

void	free_cmd_list(t_cmd *list)
{
	t_cmd	*next;
	t_redir	*ne;

	while (list)
	{
		next = list;
		list = list->next;
		if (next->cont)
			free(next->cont);
		ft_free_split(next->args);
		if (next->path)
			free(next->path);
		while (next->redir)
		{
			ne = next->redir->next;
			free(next->redir->fname);
			free(next->redir);
			next->redir = ne;
		}
		free(next);
	}
	list = NULL;
}
