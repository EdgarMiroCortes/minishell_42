#==================COLORS==================#

GREEN	=	\033[38;5;154m
RED		=	\033[38;5;197m
PURPLE	=	\033[38;5;171m
BLUE	=	\033[38;5;14m
YELLOW	=	\033[38;5;190m
NC		=	\033[0m

#=================COMMANDS=================#

CC		=	gcc
CFLAGS	=	-Wall -Wextra -Werror
INCLUDE	=	-I./inc -I./readline
RM		=	rm -fr

#==================FILES===================#

NAME		=	minishell
COMP		=	./libft/libft.a

HEADER		=	./minishell.h
LIBFT_ROOT	:=	libft/
RDLINE_ROOT	:=	readline/
DIR_OBJ		:=	temp/
INC_ROOT	:=	./

SRC_BUILTINS = builtins/changedir.c builtins/exit_built.c builtins/echo.c builtins/env_built.c builtins/export_built.c builtins/unset_built.c
SRC_EXPANS = expansor/init.c expansor/utils.c expansor/replace.c
SRC_EXECUTOR = executor/executor.c executor/child_processes.c executor/exec_utils.c executor/manage_files.c executor/heredoc_redir.c\
	executor/builtins_executor.c
SRC_PARSING = parsing/create_token_lists.c parsing/tag_contents.c parsing/create_cmd_list.c parsing/parse_cmd_args.c parsing/parse_input_line.c
SRC_ERR_MANAG = error_manager/error_messages.c error_manager/free_functions.c
MAIN = minishell.c signals.c
SRC = $(MAIN) $(SRC_PARSING)  $(SRC_EXECUTOR) $(SRC_ERR_MANAG) $(SRC_BUILTINS) $(SRC_EXPANS) 

OBJ			=	$(addprefix $(DIR_OBJ),$(SRC:.c=.o))

LIB_A		:=	$(RDLINE_ROOT)libreadline.a $(RDLINE_ROOT)libhistory.a \
				$(LIBFT_ROOT)libft.a

LIB_ADD_DIR	:=	-L$(RDLINE_ROOT) -L$(LIBFT_ROOT)

LIB_SEARCH	:=	-lreadline -lhistory -ltermcap -lft

#=================HEADERS==================#
HEADERS		:=	$(INC_ROOT)
HEADERS		+=	$(addsuffix $(INC_ROOT),$(LIBFT_ROOT))

#==================RULES===================#

all : temp libraries $(NAME)

libraries :
	@$(MAKE) -C $(LIBFT_ROOT) --no-print-directory
	@$(MAKE) rdline --no-print-directory

$(NAME) : $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) $(LIB_ADD_DIR) $(LIB_SEARCH) $(LIB_A) -o $@ #-fsanitize=address -g
	@echo "${PURPLE}==MINISHELL COMPILED==${NC}"

rdline :
	@cd ./readline/ &> /dev/null && ./configure &> /dev/null
	@make -C ./readline/ &> /dev/null
	@echo "${GREEN}==COMPILED READLINE==${NC}"

$(DIR_OBJ)%.o: %.c Makefile $(LIB_A) $(HEADER)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -DREADLINE_LIBRARY=1 $(INCLUDE) -c $< -o $@
	@echo "${YELLOW}Compiling: ${NC}$@"

temp	:
	@mkdir -p $(DIR_OBJ)

clean	:
	@$(MAKE) -C libft fclean --no-print-directory
	@$(RM) $(DIR_OBJ)
	@printf "${RED}==REMOVED OBJECTS==\n${NC}"

fclean	: clean
	@$(RM) $(NAME)
	@printf "${RED}==REMOVED MINISHELL==\n${NC}"
	@$(MAKE) -C readline clean --no-print-directory

re		: fclean all

.PHONY : all clean fclean re libraries rdline
