/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_input.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 17:24:55 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/30 13:50:18 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "../libft/libft.h"

int	process_input(t_shell *shell)
{
	if (!check_commas(shell->input))
	{
		shell->exit_status = 2;
		return (0);
	}
	shell->tokens = smart_tokenize(shell->input);
	if (!shell->tokens)
		return (0);
	expand_variables(shell);
	shell->tokens = merge_adjacent_words(shell->tokens);
	if (check_syntax(shell->tokens))
	{
		shell->exit_status = 2;
		free_tokens(shell->tokens);
		shell->tokens = NULL;
		return (0);
	}
	update_underscore_env(shell);
	if (process_all_heredocs(shell->tokens, shell) < 0)
		return (0);
	execute_command(shell);
	cleanup_temp_files(shell->tokens);
	free_tokens(shell->tokens);
	shell->tokens = NULL;
	return (0);
}

t_token_type	get_token_type(const char *token, t_quote_type quote_type)
{
	if (!token)
		return (TOKEN_WORD);
	if (quote_type != QUOTE_NONE)
		return (TOKEN_WORD);
	if (ft_strcmp(token, "|") == 0)
		return (TOKEN_PIPE);
	if (ft_strcmp(token, "<<") == 0)
		return (TOKEN_HEREDOC);
	if (ft_strcmp(token, ">>") == 0)
		return (TOKEN_APPEND);
	if (ft_strcmp(token, "<") == 0)
		return (TOKEN_REDIR_IN);
	if (ft_strcmp(token, ">") == 0)
		return (TOKEN_REDIR_OUT);
	return (TOKEN_WORD);
}
