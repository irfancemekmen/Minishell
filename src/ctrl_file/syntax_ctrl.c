/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_ctrl.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 13:24:37 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/25 15:04:58 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "../libft/libft.h"

static int	is_operator(t_token_type type)
{
	return (type == TOKEN_PIPE || type == TOKEN_REDIR_IN
		|| type == TOKEN_REDIR_OUT || type == TOKEN_APPEND
		|| type == TOKEN_HEREDOC);
}

static int	is_redirect(t_token_type type)
{
	return (type == TOKEN_REDIR_IN || type == TOKEN_REDIR_OUT
		|| type == TOKEN_APPEND || type == TOKEN_HEREDOC);
}

static int	check_redirect_syntax(t_token *curr)
{
	if (is_redirect(curr->type) && (!curr->next
			|| is_operator(curr->next->type)))
	{
		ft_putstr_fd(" syntax error near unexpected token `", 2);
		if (curr->next)
			ft_putstr_fd(curr->next->value, 2);
		else
			ft_putstr_fd("newline", 2);
		ft_putstr_fd("'\n", 2);
		return (1);
	}
	return (0);
}

static int	check_end_operator(t_token *curr)
{
	if (!curr->next && is_operator(curr->type))
	{
		ft_putstr_fd(" syntax error near unexpected token `newline'\n", 2);
		return (1);
	}
	return (0);
}

int	check_syntax(t_token *tokens)
{
	t_token	*curr;

	curr = tokens;
	if (!curr)
		return (0);
	if (curr->type == TOKEN_PIPE)
	{
		ft_putstr_fd(" syntax error near unexpected token `|'\n", 2);
		return (1);
	}
	while (curr)
	{
		if (check_redirect_syntax(curr))
			return (1);
		if (check_end_operator(curr))
			return (1);
		curr = curr->next;
	}
	return (0);
}
