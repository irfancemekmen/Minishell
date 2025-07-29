/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 17:28:58 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/29 13:47:10 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"

int	check_commas(char *input)
{
	static int	k = 0;
	static char	a = '\0';
	int			i;

	i = 0;
	while (input && input[i])
	{
		if (a == '\0' && (input[i] == '\'' || input[i] == '\"'))
		{
			a = input[i];
			k++;
		}
		else if (a && (a == input[i]))
		{
			a = '\0';
			k++;
		}
		i++;
	}
	if (k % 2 == 1)
	{
		ft_putstr_fd("syntax error\n", 2);
		return (k = 0, a = '\0', 0);
	}
	return (k = 0, a = '\0', 1);
}

static void	update_underscore_env_v2(t_shell *shell, t_token *current)
{
	t_token	*last_world;

	while (current)
	{
		if (current->type == TOKEN_WORD)
			last_world = current;
		else if (current->type == TOKEN_HEREDOC
			|| current->type == TOKEN_REDIR_IN
			|| current->type == TOKEN_REDIR_OUT
			|| current->type == TOKEN_APPEND)
		{
			if (current->next)
				current = current->next;
		}
		current = current->next;
	}
	if (last_world && last_world->value)
		set_env(shell, "_", last_world->value);
}

void	update_underscore_env(t_shell *shell)
{
	t_token	*current;
	t_token	*last_world;
	int		has_pipe;

	if (!shell->tokens)
	{
		set_env(shell, "_", "");
		return ;
	}
	has_pipe = 0;
	current = shell->tokens;
	while (current)
	{
		if (current->type == TOKEN_PIPE)
		{
			has_pipe = 1;
			break ;
		}
		current = current->next;
	}
	if (has_pipe)
		return ;
	last_world = NULL;
	current = shell->tokens;
	update_underscore_env_v2(shell, current);
}
