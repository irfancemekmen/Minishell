/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 16:36:11 by iekmen            #+#    #+#             */
/*   Updated: 2025/08/04 16:30:05 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define MINISHELL "MINISHELL>$ "

# include <stdbool.h>
# include <sys/wait.h>

typedef enum e_token_type
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_REDIR_IN,
	TOKEN_REDIR_OUT,
	TOKEN_APPEND,
	TOKEN_HEREDOC
}					t_token_type;

typedef enum s_quote_type
{
	QUOTE_NONE,
	QUOTE_SINGLE,
	QUOTE_DOUBLE,
}					t_quote_type;

typedef struct s_stdio_backup
{
	int				stdin_fd;
	int				stdout_fd;
}					t_stdio_backup;

typedef struct s_token
{
	char			*value;
	t_token_type	type;
	t_quote_type	quote_type;
	bool			add_merge;
	struct s_token	*next;
}					t_token;

typedef struct s_malloc
{
	void			*ptr;
	struct s_malloc	*next;
}					t_malloc;

typedef struct s_env
{
	char			*name;
	char			*value;
	struct s_env	*next;
}					t_env;

typedef struct s_export
{
	char			*name;
	struct s_export	*next;
}					t_export;

typedef struct s_shell
{
	char			*input;
	t_env			*env;
	t_export		*exp;
	int				exit_status;
	t_token			*tokens;
	t_stdio_backup	*backup;
}					t_shell;

typedef struct s_raw_token
{
	char			*value;
	t_quote_type	quote_type;
}					t_raw_token;

extern int			g_signal;

void				safe_exit(int status);
int					ft_cd(t_token *cmd, t_shell *shell);
int					ft_echo(t_token *cmd, t_shell *shell);
int					ft_env(t_shell *shell);
int					ft_exit(t_token *cmd);
int					ft_export(t_shell *shell, t_token *cmd);
int					ft_pwd(t_shell *shell);
int					ft_unset(t_shell *shell, t_token *cmd);
int					return_status(t_shell *shell, int code);
void				cleanup_shell(t_shell *shell);
int					check_syntax(t_token *tokens);
char				*get_full_path(char *cmd, t_env *env);
int					execute_pipeline(t_shell *shell, int num_pipes);
int					wait_for_children(pid_t last_pid);
int					execute_simple_command(t_shell *shell, t_token *cmd_tokens);
void				exec_child_command(t_shell *shell, t_token *cmd_tokens);
void				shell_lvl(t_shell *shell);
int					double_shell(t_shell *shell);
int					is_builtin(const char *cmd);
int					exec_builtin(t_shell *shell, t_token *cmd);
int					execute_command(t_shell *shell);
char				*expand_dollar_with_quotes(char *str, t_shell *shell,
						int heredoc_flag);
void				word_split_tokens(t_token **head);
char				*expand_token(t_token *token, t_shell *shell,
						int heredoc_flag);
char				*remove_quotes(char *str);
void				remove_empty_tokens(t_token **head);
void				expand_variables(t_shell *shell);
void				*ft_malloc(unsigned int size);
t_token				*filter_redirections(t_token *tokens);
int					handle_redirections(t_token *cmd);
int					write_heredoc_to_temp(char *delimiter, int quote_type,
						t_shell *shell, char *temp_filename);
int					process_all_heredocs(t_token *tokens, t_shell *shell);
void				cleanup_temp_files(t_token *tokens);
void				handle_prompt(int signal);
void				handle_sigquit(int signal);
void				handle_exec(int signal);
void				handle_heredoc_sig(int signal);
void				set_signal_handler(int type);
t_token				*merge_adjacent_words(t_token *tokens);
t_raw_token			extract_token(const char *s, int *i, bool *add_merge);
char				*append_and_free(char *s1, char *s2);
t_token				*smart_tokenize(const char *s);
void				free_tokens(t_token *head);
char				**token_list_to_array(t_token *token);
char				**env_list_to_envp(t_env *env);
char				*get_env_value(t_env *env, char *name);
char				*env_name(char *env);
char				*env_value(char *env);
t_token				*copy_token_sublist(t_token *start, t_token *end);
void				handle_child_process_2(int i, int num_pipes, int *pipefd);
void				save_std_fds(t_stdio_backup *backup);
void				restore_std_fds(t_stdio_backup *backup);
t_export			*add_export_list(char *str, t_export *exp);
void				print_export_vars(t_env *env, t_export *exp);
int					unset_env(t_env **env, char *value);
int					is_space(char c);
int					is_operator_char(char c);
void				parse_normal_chars(const char *s, int *i);
int					check_commas(char *input);
void				ft_free_strs(char **strs);
int					ft_strcmp(const char *s1, const char *s2);
t_token				*create_token(const char *value, t_token_type type);
void				add_token(t_token **list, t_token *new_token);
void				set_env(t_shell *shell, const char *name,
						const char *value);
char				*ft_getenv(t_env *env_list, const char *name);
int					process_input(t_shell *shell);
t_token_type		get_token_type(const char *token, t_quote_type quote_type);
void				gc_add_list(void *ptr);
void				ft_free(void *ptr);
void				free_list(void);
t_malloc			**ptr_struct(void);
void				struct_util(t_token **head, t_token **last,
						t_token *new_token);
void				print_invalid_export(char *value, t_shell *shell);
void				line_null(char *line, int temp_fd);
void				update_underscore_env(t_shell *shell);
void				handle_variable_expansion_2(int *i, char *str,
						t_shell *shell, char **result);

#endif
