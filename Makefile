NAME = minishell

CC = cc
CFLAGS = -Wall -Wextra -Werror
READLINE = -lreadline

SRC_DIR = src/
INC_DIR = include/
OBJ_DIR = build/
LIBFT_DIR = libft/

SRC_FILES = main.c									\
			process_input.c							\
			built/ft_cd.c							\
			built/ft_echo.c							\
			built/ft_env.c							\
			built/ft_exit.c							\
			built/ft_export.c						\
			built/ft_pwd.c							\
			built/ft_unset.c						\
			cleanup/status.c						\
			ctrl_file/syntax_ctrl.c					\
			execute/execute.c						\
			execute/exec_path.c						\
			execute/exec_pipe.c						\
			execute/exec_simple.c					\
			execute/exec_util.c						\
			expander/expand.c						\
			expander/expand_split.c					\
			expander/expand_util.c					\
			expander/expand_dollar_with_quotes.c	\
			garbage_collector/ft_malloc.c			\
			redirections/redir.c					\
			redirections/filter_redir.c				\
			redirections/handle_redir.c				\
			redirections/heredoc_redir.c			\
			signal/signals.c						\
			signal/signal_utils.c					\
			tokenize/add_merge.c					\
			tokenize/mini_split.c					\
			tokenize/mini_split_2.c					\
			tokenize/token_free.c					\
			utils/convert.c							\
			utils/env.c								\
			utils/exec_pipe_util.c					\
			utils/fds_restore.c						\
			utils/ft_add_export.c					\
			utils/ft_export_util.c					\
			utils/ft_unset_util.c					\
			utils/mini_split_util.c					\
			utils/utils.c							\
			utils/process_utils.c

SRCS = $(addprefix $(SRC_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJ_DIR), $(SRC_FILES:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	@$(MAKE) -C $(LIBFT_DIR)
	@$(CC) $(CFLAGS) $(OBJS) -L$(LIBFT_DIR) -lft $(READLINE) -o $(NAME)

$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean
	@rm -rf $(OBJ_DIR)

fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
