/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 12:45:00 by iekmen            #+#    #+#             */
/*   Updated: 2025/08/04 10:46:30 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

static void	execute_external_command(char **argv, char *path, t_shell *shell)
{
	struct stat	path_stat;

	if (!path)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(argv[0], STDERR_FILENO);
		ft_putstr_fd(": command not found\n", STDERR_FILENO);
		free_list();
		exit(127);
	}
	if (stat(path, &path_stat) == 0 && S_ISDIR(path_stat.st_mode))
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(path, STDERR_FILENO);
		ft_putstr_fd(": Is a directory\n", STDERR_FILENO);
		free_list();
		exit(126);
	}
	execve(path, argv, env_list_to_envp(shell->env));
	perror("minishell: execve");
	free_list();
	exit(126);
}

int	wait_for_children(pid_t last_pid)
{
	int	status;
	int	exit_status;
	int	sig;

	waitpid(last_pid, &status, 0);
	if (WIFEXITED(status))
		exit_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		sig = WTERMSIG(status);
		exit_status = 128 + sig;
	}
	else
		exit_status = 1;
	while (wait(NULL) > 0)
		;
	return (exit_status);
}

int	execute_simple_command(t_shell *shell, t_token *cmd_tokens)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (1);
	}
	set_signal_handler(1);
	if (pid == 0)
	{
		if (double_shell(shell))
			shell_lvl(shell);
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		if (handle_redirections(cmd_tokens) == -1)
		{
			free_list();
			exit(1);
		}
		exec_child_command(shell, cmd_tokens);
	}
	if (double_shell(shell))
		set_signal_handler(3);
	return (wait_for_children(pid));
}

void	exec_child_command(t_shell *shell, t_token *cmd_tokens)
{
	t_token	*filtered_cmd;
	char	**argv;
	char	*path;
	int		exit_status;

	filtered_cmd = filter_redirections(cmd_tokens);
	if (!filtered_cmd)
	{
		free_list();
		exit(0);
	}
	if (is_builtin(filtered_cmd->value))
	{
		exit_status = exec_builtin(shell, filtered_cmd);
		free_list();
		exit(exit_status);
	}
	argv = token_list_to_array(filtered_cmd);
	if (!argv[0])
	{
		free_list();
		exit(0);
	}
	path = get_full_path(argv[0], shell->env);
	execute_external_command(argv, path, shell);
}
