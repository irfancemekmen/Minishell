/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_redir.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 13:11:45 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/24 13:14:04 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

static int	token_redir_in(t_token *cmd)
{
	int	fd;

	if (!cmd->next || cmd->next->type != TOKEN_WORD)
		return (ft_putendl_fd("syntax error near unexpected token", 2), -1);
	fd = open(cmd->next->value, O_RDONLY);
	if (fd < 0)
		return (perror(cmd->next->value), -1);
	if (dup2(fd, STDIN_FILENO) < 0)
	{
		close(fd);
		return (perror("dup2"), -1);
	}
	close(fd);
	return (0);
}

static int	token_redir_out(t_token *cmd)
{
	int	fd;

	if (!cmd->next || cmd->next->type != TOKEN_WORD)
		return (ft_putendl_fd("syntax error near unexpected token", 2), -1);
	fd = open(cmd->next->value, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return (perror(cmd->next->value), -1);
	if (dup2(fd, STDOUT_FILENO) < 0)
	{
		close(fd);
		return (perror("dup2"), -1);
	}
	close(fd);
	return (0);
}

static int	token_append(t_token *cmd)
{
	int	fd;

	if (!cmd->next || cmd->next->type != TOKEN_WORD)
		return (ft_putendl_fd("syntax error near unexpected token", 2), -1);
	fd = open(cmd->next->value, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd < 0)
		return (perror(cmd->next->value), -1);
	if (dup2(fd, STDOUT_FILENO) < 0)
	{
		close(fd);
		return (perror("dup2"), -1);
	}
	close(fd);
	return (0);
}

static int	process_redir_token(t_token *curr)
{
	if (curr->type == TOKEN_REDIR_IN && curr->quote_type == QUOTE_NONE)
	{
		if (token_redir_in(curr) == -1)
			return (-1);
	}
	else if (curr->type == TOKEN_REDIR_OUT && curr->quote_type == QUOTE_NONE)
	{
		if (token_redir_out(curr) == -1)
			return (-1);
	}
	else if (curr->type == TOKEN_APPEND && curr->quote_type == QUOTE_NONE)
	{
		if (token_append(curr) == -1)
			return (-1);
	}
	return (0);
}

int	handle_redirections(t_token *cmd)
{
	t_token	*curr;

	curr = cmd;
	while (curr)
	{
		if (process_redir_token(curr) == -1)
			return (-1);
		curr = curr->next;
	}
	return (0);
}
