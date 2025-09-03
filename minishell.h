/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcaball <alcaball@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/14 16:55:50 by alcaball          #+#    #+#             */
/*   Updated: 2024/02/02 10:16:30 by alcaball         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <errno.h>
# include <fcntl.h>
# include "libft/libft.h"
# include <signal.h>
# include <stdio.h>
# include <sys/stat.h>
# include "readline.h"
# include "history.h"
# include <limits.h>

# define IN 0
# define OUT 1

# define NORMAL 1
# define PROCESS 2

# define SIMQ 39
# define DOBQ 34

/* EXIT CODES */
# define PERM_DENIED_CMD 126

typedef enum e_builtins
{
	CD = 1,
	PWD = 2,
	EXIT = 3,
	ECHO = 4,
	EXPORT = 5,
	UNSET = 6,
	ENV = 7
}	t_builtin;

typedef enum e_token_types
{
	PIPE = 1,
	INFILE = 3,
	OUTFILE = 4,
	OUT_APP = 5,
	HERE_DOC = 6,
	ARCHIVO = 8,
	CMD = 9
}	t_type;

typedef enum e_accesses
{
	PERM_OK = 0,
	PERM_DEN_FILE = 401,
	PERM_DEN_CMD = 2,
	CMD_NOT_FND = 3,
	FILE_NOT_FND = 400,
	IS_DIRECTORY = 500
}	t_perm;

typedef struct s_redir
{
	struct s_redir	*next;
	char			*fname;
	int				fd;
	t_type			type;
	t_perm			perm;
}	t_redir;

typedef struct s_command
{
	t_redir				*redir;
	struct s_command	*next;
	char				**args;
	char				*path;
	char				*cont;
	t_perm				perm;
}	t_cmd;

typedef struct s_token
{
	struct s_token	*next;
	char			*content;
	int				type;
}	t_token;

typedef struct s_item
{
	int				is_env;
	char			*name;
	char			*content;
	int				retvalue;
	struct s_item	*next;
}	t_item;

/* SIGNALS.C */
void	init_signals(int type);
void	sig_handler_child(int signum);
void	sig_handler(int signal);

void	*my_malloc(size_t size);

/*=========================================PARSING */

/* CREATE_TOKEN_LISTS.C */
t_token	*create_input_list(char *input, int *code);
int		parse_input_list(t_token *list);

/* TAG_CONTENTS.C */
void	tag_files(t_token *list);

/* CREATE_CMD_LIST.C */
t_cmd	*token_to_command(t_token *list);
t_redir	*add_redir_node(t_token *list);

/* PARSE_CMD_ARGS.C */
void	separate_args(t_cmd *cmds);
size_t	ft_search_split(char const *s, size_t i);

/* PARSE_INPUT_LINE.C */
int		check_forbidden(char *line);
int		check_unclosed_quotes(char *line);
int		empty_line(char *line);
int		parse_line(char *line, int *code);

/* TRIMLINE.C */
char	*trim_line(char *input);

/*=========================================EXPANSOR */

/* MAIN (NO DEBERIA) */
void	sig_handler(int signal);

/* EXPANSOR.C */
char	*find_name(char *str, int i);
void	expansor(t_token *head, t_item *vars);
void	ft_expansor(t_cmd *cmds, t_item *item);
char	*ft_expand_var(char *arg, int i, t_item *item);
char	*remove_quotes(t_item *item, char *str);

/* UTILS.C */
char	*ft_select_break(int ascii);
int		ft_check(char *str, char c);
char	*join_exp(char *s1, char *s2);
int		ft_splitlen(char **spl);

/* INIT.C */
t_item	*init_env(char **env);
void	init_item(char *str, t_item *item);
int		print_env(t_item *item);
char	**transform_env(t_item *item);
int		lstsize(t_item *item);
char	*get_var_value(char *name, t_item *vars);

/* UPDATE_SHLVL.C */
void	init_shlvl(t_item *item);

/*=========================================EXECUTOR */
/* EXECUTOR.C */
int		execute_commands(t_cmd *list, t_item *vars);
void	duptemp(int *stdtmp, int flag);

/* BUILTINS_EXECUTOR.C */
int		exec_builtins(t_cmd *cmd, t_item *vars);
int		check_is_builtin(char *cmd);
int		exec_one_builtin(t_cmd *cmd, int *stdtmp, t_item *vars);

/* MANAGE FILES.C  */
void	open_cmd_redirs(t_redir *head);
void	close_fds(t_redir *redir);
int		find_last_redir(t_redir *redir, int flag);
int		check_file_permissions(char *fname, int type);
int		check_is_dir(char *fname);

/* CHILD_PROCESSES.C */
void	child_process(t_cmd *cmd, t_item *vars, int *pipes);
void	error_exit(t_cmd *cmd);
int		check_cmd_permissions(char *cmdpath, char *name);

/* EXEC_UTILS.C */
char	**check_path_var(char **envp);
char	*parse_comms(char *cmd, char **paths);

/* HEREDOC_REDIR.C */
int		write_heredoc(char *eof, char *fname, t_item *vars);
void	open_heredocs(t_cmd *cmd, t_item *vars);

/*=========================================BUILTINTS*/
/* CHANGEDIR.C */
int		exec_cd(t_cmd *cmd, t_item *vars);
int		exec_pwd(void);

/* EXIT_BUILT.C */
int		exec_exit(t_cmd *cmd);

/* ECHO.C */
int		exec_echo(t_cmd *cmd);

int		ft_unset(char **arg, t_item *item);
int		ft_export(char **arg, t_item *item);

/*=========================================ERROR_MANAGER*/
/* ERROR_MESSAGES.C */
void	ft_free_split(char **split);
int		ft_error_msg(int code, char *msg);

/* FREE_FUNCTIONS.C */
void	free_token_list(t_token *list);
void	free_env(t_item *vars);
void	free_cmd_list(t_cmd *list);

#endif