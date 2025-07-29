/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 12:32:24 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/28 11:27:54 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "../libft/libft.h"
#include <readline/history.h>
#include <readline/readline.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

static void	shell_null(t_shell **shell)
{
	(*shell) = (t_shell *)ft_malloc(sizeof(t_shell));
	(*shell)->env = NULL;
	(*shell)->exp = NULL;
	(*shell)->tokens = NULL;
	(*shell)->exit_status = 0;
	(*shell)->backup = (t_stdio_backup *)ft_malloc(sizeof(t_stdio_backup));
	(*shell)->backup->stdin_fd = STDIN_FILENO;
	(*shell)->backup->stdout_fd = STDOUT_FILENO;
}

static void	clone_env(char **env, t_shell **shell)
{
	t_env	*node;
	t_env	*last;
	int		i;

	i = 0;
	last = NULL;
	while (env[i])
	{
		node = (t_env *)ft_malloc(sizeof(t_env));
		node->name = env_name(env[i]);
		node->value = env_value(env[i]);
		node->next = NULL;
		if ((*shell)->env == NULL)
		{
			(*shell)->env = node;
			last = node;
		}
		else
		{
			last->next = node;
			last = node;
		}
		i++;
	}
}

char	*ft_getenv(t_env *env_list, const char *name)
{
	while (env_list)
	{
		if (ft_strcmp(env_list->name, name) == 0)
			return (env_list->value);
		env_list = env_list->next;
	}
	return (NULL);
}

static void	start_shell(t_shell *shell)
{
	while (1)
	{
		set_signal_handler(0);
		shell->input = readline(MINISHELL);
		if (shell->input != NULL)
			gc_add_list(shell->input);
		if (g_signal == SIGINT)
			shell->exit_status = 130;
		if (shell->input == NULL)
		{
			printf("exit\n");
			break ;
		}
		else if (shell->input[0])
		{
			add_history(shell->input);
			process_input(shell);
		}
		shell->input = NULL;
	}
}

int	main(int ac, char **av, char **env)
{
	t_shell	*shell;
	int		exit_status;

	(void)av;
	if (ac != 1)
	{
		printf("minishell: %s: No such file or directory\n", av[1]);
		return (127);
	}
	shell_null(&shell);
	clone_env(env, &shell);
	start_shell(shell);
	exit_status = shell->exit_status;
	cleanup_shell(shell);
	return (exit_status);
}
