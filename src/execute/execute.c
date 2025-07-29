/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 12:28:54 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/29 13:46:56 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

int	is_builtin(const char *cmd)
{
	if (!cmd)
		return (0);
	return ((!ft_strcmp(cmd, "echo") && ft_strlen(cmd) == 4) || (!ft_strcmp(cmd,
				"cd") && ft_strlen(cmd) == 2) || (!ft_strcmp(cmd, "pwd")
			&& ft_strlen(cmd) == 3) || (!ft_strcmp(cmd, "export")
			&& ft_strlen(cmd) == 6) || (!ft_strcmp(cmd, "unset")
			&& ft_strlen(cmd) == 5) || (!ft_strcmp(cmd, "env")
			&& ft_strlen(cmd) == 3) || (!ft_strcmp(cmd, "exit")
			&& ft_strlen(cmd) == 4));
}

int	exec_builtin(t_shell *shell, t_token *cmd)
{
	int	ret;

	ret = 0;
	if (!cmd || !cmd->value)
		return (1);
	if (!ft_strcmp(cmd->value, "echo") && ft_strlen(cmd->value) == 4)
		ret = ft_echo(cmd, shell);
	else if (!ft_strcmp(cmd->value, "cd") && ft_strlen(cmd->value) == 2)
		ret = ft_cd(cmd, shell);
	else if (!ft_strcmp(cmd->value, "pwd") && ft_strlen(cmd->value) == 3)
		ret = ft_pwd(shell);
	else if (!ft_strcmp(cmd->value, "export") && ft_strlen(cmd->value) == 6)
		ret = ft_export(shell, cmd);
	else if (!ft_strcmp(cmd->value, "unset") && ft_strlen(cmd->value) == 5)
		ret = ft_unset(shell, cmd);
	else if (!ft_strcmp(cmd->value, "env"))
		ret = ft_env(shell);
	else if (!ft_strcmp(cmd->value, "exit") && ft_strlen(cmd->value) == 4)
		ret = ft_exit(cmd);
	shell->exit_status = ret;
	return (ret);
}

static int	execute_none_pipe(t_shell *shell)
{
	t_token	*filtered_cmd;

	if (is_builtin(shell->tokens->value))
	{
		save_std_fds(shell->backup);
		if (handle_redirections(shell->tokens) == -1)
		{
			restore_std_fds(shell->backup);
			return (return_status(shell, 1));
		}
		filtered_cmd = filter_redirections(shell->tokens);
		if (filtered_cmd)
		{
			exec_builtin(shell, filtered_cmd);
			ft_free(filtered_cmd);
		}
		restore_std_fds(shell->backup);
		return (shell->exit_status);
	}
	shell->exit_status = execute_simple_command(shell, shell->tokens);
	return (shell->exit_status);
}

int	execute_command(t_shell *shell)
{
	t_token	*curr;
	int		num_pipes;

	update_underscore_env(shell);
	if (!shell->tokens)
		return (0);
	set_signal_handler(0);
	num_pipes = 0;
	curr = shell->tokens;
	while (curr)
	{
		if (curr->type == TOKEN_PIPE)
			num_pipes++;
		curr = curr->next;
	}
	if (num_pipes == 0)
	{
		execute_none_pipe(shell);
		return (shell->exit_status);
	}
	else
		shell->exit_status = execute_pipeline(shell, num_pipes);
	return (shell->exit_status);
}
