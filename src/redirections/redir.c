/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 13:07:21 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/28 14:25:31 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>
#include <unistd.h>

void	line_null(char *line, int temp_fd)
{
	if (line)
	{
		write(temp_fd, line, ft_strlen(line));
		write(temp_fd, "\n", 1);
	}
	else
		write(temp_fd, "\n", 1);
}

static char	*create_temp_file(void)
{
	static int	counter = 0;
	char		*temp_name;
	char		*counter_str;

	counter_str = ft_itoa(counter++);
	temp_name = ft_strjoin("/tmp/minishell_heredoc_", counter_str);
	ft_free(counter_str);
	return (temp_name);
}

static int	process_single_heredoc(t_token *curr, t_shell *shell)
{
	char	*temp;

	if (!curr->next || curr->next->type != TOKEN_WORD)
	{
		ft_putendl_fd("syntax error near unexpected token", STDERR_FILENO);
		return (-1);
	}
	temp = create_temp_file();
	if (!temp)
		return (-1);
	if (write_heredoc_to_temp(curr->next->value, curr->next->quote_type, shell,
			temp) < 0)
	{
		ft_free(temp);
		return (-1);
	}
	ft_free(curr->next->value);
	curr->next->value = temp;
	curr->next->type = TOKEN_WORD;
	curr->type = TOKEN_REDIR_IN;
	return (0);
}

int	process_all_heredocs(t_token *tokens, t_shell *shell)
{
	t_token	*curr;

	curr = tokens;
	while (curr)
	{
		if (curr->type == TOKEN_HEREDOC && curr->quote_type == QUOTE_NONE)
		{
			if (process_single_heredoc(curr, shell) == -1)
			{
				cleanup_temp_files(shell->tokens);
				free_tokens(shell->tokens);
				shell->tokens = NULL;
				return (-1);
			}
		}
		curr = curr->next;
	}
	return (0);
}

void	cleanup_temp_files(t_token *tokens)
{
	t_token	*current;

	current = tokens;
	while (current)
	{
		if (current->type == TOKEN_REDIR_IN && current->next
			&& current->next->value && ft_strncmp(current->next->value,
				"/tmp/minishell_heredoc_", 23) == 0)
		{
			unlink(current->next->value);
		}
		current = current->next;
	}
}
