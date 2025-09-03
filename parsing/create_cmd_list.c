/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd_list.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/21 15:50:13 by albert            #+#    #+#             */
/*   Updated: 2024/02/02 10:23:24 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	redir_count(t_token *list)
{
	int	i;

	i = 0;
	if (list == NULL)
		return (0);
	while (list && list->type != PIPE)
	{
		if (list->type == ARCHIVO)
			i++;
		list = list->next;
	}
	return (i);
}

t_redir	*add_redir_node(t_token *list)
{
	t_redir	*node;
	t_redir	*head;
	int		count;

	count = redir_count(list);
	if (count == 0)
		return (NULL);
	node = my_malloc(sizeof(*node));
	head = node;
	while (count > 0)
	{
		while (list && list->type == CMD)
			list = list->next;
		node->type = list->type;
		node->perm = PERM_OK;
		list = list->next;
		node->fname = ft_strdup(list->content);
		if (--count < 1)
			break ;
		node->next = my_malloc(sizeof(*node));
		node = node->next;
		list = list->next;
	}
	node->next = NULL;
	return (head);
}

void	cmd_node_init(t_cmd *cmds, char *content)
{
	char	*temp;
	char	*tmp2;

	temp = cmds->cont;
	tmp2 = ft_strjoin(temp, " ");
	cmds->cont = ft_strjoin(tmp2, content);
	free(temp);
	free(tmp2);
	cmds->args = NULL;
	cmds->path = NULL;
	cmds->perm = PERM_OK;
}

t_cmd	*token_to_command(t_token *list)
{
	t_cmd	*cmds;
	t_cmd	*head;

	if (list == NULL)
		return (NULL);
	cmds = my_malloc(sizeof(*cmds));
	head = cmds;
	while (list != NULL)
	{
		cmds->redir = add_redir_node(list);
		cmds->cont = NULL;
		while (list && list->type != PIPE)
		{
			if (list->type == CMD)
				cmd_node_init(cmds, list->content);
			list = list->next;
		}
		if (!list)
			break ;
		cmds->next = my_malloc(sizeof(*cmds));
		cmds = cmds->next;
		list = list->next;
	}
	cmds->next = NULL;
	return (separate_args(head), head);
}
