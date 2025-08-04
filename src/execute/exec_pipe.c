/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 13:12:27 by iekmen            #+#    #+#             */
/*   Updated: 2025/08/04 10:46:43 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <sys/wait.h>
#include <unistd.h>

static t_token	*handle_child_process(t_token *cmd_start, t_token *cmd_end,
		int *in_fd)
{
	t_token	*sub_cmd;

	set_signal_handler(3);
	sub_cmd = copy_token_sublist(cmd_start, cmd_end);
	if ((*in_fd) != STDIN_FILENO)
	{
		dup2((*in_fd), STDIN_FILENO);
		close((*in_fd));
	}
	return (sub_cmd);
}

static t_token	*cmd_next_func(t_token *cmd_start, int i, int num_pipes,
		int *pipefd)
{
	t_token	*cmd_end;

	cmd_end = cmd_start;
	while (cmd_end && cmd_end->type != TOKEN_PIPE)
		cmd_end = cmd_end->next;
	if (i < num_pipes)
		pipe(pipefd);
	return (cmd_end);
}

static t_token	*handle_parent_process(int *in_fd, int total, int *pipefd,
		t_token *cmd_end)
{
	t_token	*cmd_start;

	cmd_start = NULL;
	if ((*in_fd) != STDIN_FILENO)
		close((*in_fd));
	if (total < 0)
	{
		close(pipefd[1]);
		(*in_fd) = pipefd[0];
	}
	if (cmd_end)
	{
		cmd_start = cmd_end->next;
		return (cmd_start);
	}
	return (0);
}

static int	execute_while(int num_pipes, t_shell *shell, int in_fd, int i)
{
	int		pipefd[2];
	t_token	*sub_cmd;
	t_token	*cmd_start;
	t_token	*cmd_end;
	pid_t	pid;

	cmd_start = shell->tokens;
	cmd_end = NULL;
	i = -1;
	while (++i < num_pipes + 1)
	{
		cmd_end = cmd_next_func(cmd_start, i, num_pipes, pipefd);
		pid = fork();
		if (pid == 0)
		{
			sub_cmd = handle_child_process(cmd_start, cmd_end, &in_fd);
			handle_child_process_2(i, num_pipes, pipefd);
			exec_child_command(shell, sub_cmd);
		}
		cmd_start = handle_parent_process(&in_fd, (i - num_pipes), pipefd,
				cmd_end);
	}
	set_signal_handler(1);
	return (wait_for_children(pid));
}

int	execute_pipeline(t_shell *shell, int num_pipes)
{
	int	in_fd;
	int	exit_stat;
	int	i;

	in_fd = STDIN_FILENO;
	i = 0;
	exit_stat = execute_while(num_pipes, shell, in_fd, i);
	set_signal_handler(1);
	return (exit_stat);
}
