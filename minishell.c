/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/14 16:36:51 by emiro-co          #+#    #+#             */
/*   Updated: 2024/02/02 10:14:19 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

//mallocs a value and if return is NULL exits program
void	*my_malloc(size_t size)
{
	void	*thing;

	thing = malloc(size);
	if (thing == NULL)
	{
		perror("malloc: ");
		exit(errno);
	}
	else
		return (thing);
}

void	update_vars_exitcode(t_item *vars)
{
	int	code;

	code = vars->retvalue;
	while (vars->next)
	{
		if (strncmp("?", vars->name, 2) == 0)
		{
			free(vars->content);
			vars->content = ft_itoa(code);
		}
		vars = vars->next;
	}
}

int	main_loop(char *input, t_item *vars, t_cmd **cmd_list)
{
	t_token	*go;

	add_history(input);
	if (parse_line(input, &vars->retvalue) == -1)
	{
		update_vars_exitcode(vars);
		free(input);
		return (-1);
	}
	go = create_input_list(input, &vars->retvalue);
	free(input);
	if (go == NULL)
	{
		update_vars_exitcode(vars);
		return (-1);
	}
	*cmd_list = token_to_command(go);
	free_token_list(go);
	if (*cmd_list == NULL)
		return (-1);
	ft_expansor(*cmd_list, vars);
	return (1);
}

int	main(int argc, char **argv, char **env)
{
	char	*input;
	t_item	*vars;
	t_cmd	*cmd_list;

	(void) argv;
	(void) argc;
	rl_catch_signals = 0;
	cmd_list = NULL;
	input = "Hello World!";
	vars = init_env(env);
	init_signals(NORMAL);
	while (input)
	{
		input = readline("\033[38;5;171m42minishell: \033[0m");
		if (input && input[0] != '\0')
		{
			if (main_loop(input, vars, &cmd_list) < 0)
				continue ;
			execute_commands(cmd_list, vars);
			update_vars_exitcode(vars);
			free_cmd_list(cmd_list);
		}
	}
	free_env(vars);
	return (0);
}
