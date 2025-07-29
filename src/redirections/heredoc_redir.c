/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_redir.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 13:09:33 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/29 12:56:57 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <fcntl.h>
#include <readline/readline.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int	handle_heredoc_line(char *line, char *delimiter, int temp_fd,
		char *temp)
{
	if (g_signal == SIGINT)
	{
		if (line)
			ft_free(line);
		close(temp_fd);
		unlink(temp);
		free_list();
		exit(130);
	}
	if (!line)
	{
		ft_putstr_fd("minishell: warning: here-document ", STDERR_FILENO);
		ft_putstr_fd("delimited by end-of-file (wanted `", STDERR_FILENO);
		ft_putstr_fd(delimiter, STDERR_FILENO);
		ft_putendl_fd("')", STDERR_FILENO);
		return (0);
	}
	if (delimiter && line && ft_strcmp(line, delimiter) == 0)
	{
		ft_free(line);
		return (0);
	}
	return (1);
}

static char	*process_heredoc_line(char *line, int expand, t_shell *shell)
{
	char	*expanded;
	t_token	temp;

	if (expand)
	{
		temp.value = ft_strdup(line);
		temp.type = TOKEN_WORD;
		temp.quote_type = QUOTE_NONE;
		expanded = expand_token(&temp, shell, 1);
		ft_free(temp.value);
		return (expanded);
	}
	return (line);
}

static void	heredoc_child_process(char *delimiter, int expand, t_shell *shell,
		char *temp)
{
	int		temp_fd;
	char	*line;

	temp_fd = open(temp, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (temp_fd < 0)
	{
		perror("open temp file");
		free_list();
		exit(1);
	}
	while (1)
	{
		line = readline("> ");
		if (line != NULL)
			gc_add_list(line);
		if (!handle_heredoc_line(line, delimiter, temp_fd, temp))
			break ;
		line = process_heredoc_line(line, expand, shell);
		line_null(line, temp_fd);
		ft_free(line);
	}
	close(temp_fd);
	free_list();
	exit(0);
}

static int	handle_child_exit_status(int status, t_shell *shell)
{
	int	exit_code;
	int	sig;

	if (WIFEXITED(status))
	{
		exit_code = WEXITSTATUS(status);
		if (exit_code == 130)
		{
			shell->exit_status = 130;
			return (-1);
		}
	}
	else if (WIFSIGNALED(status))
	{
		sig = WTERMSIG(status);
		if (sig == SIGINT)
		{
			shell->exit_status = 130;
			return (-1);
		}
	}
	return (0);
}

int	write_heredoc_to_temp(char *delimiter, int quote_type, t_shell *shell,
		char *temp_filename)
{
	int		expand;
	int		status;
	pid_t	pid;

	if (quote_type == QUOTE_SINGLE || quote_type == QUOTE_DOUBLE)
		expand = 0;
	else
		expand = 1;
	pid = fork();
	if (pid == -1)
		return (perror("fork"), -1);
	if (pid == 0)
	{
		set_signal_handler(2);
		heredoc_child_process(delimiter, expand, shell, temp_filename);
	}
	else
	{
		set_signal_handler(3);
		waitpid(pid, &status, 0);
		set_signal_handler(0);
		if (handle_child_exit_status(status, shell) == -1)
			return (-1);
	}
	return (0);
}
