/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   filter_redir.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 13:06:53 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 13:29:02 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"

static int	is_redir_token(t_token *token)
{
	return ((token->type == TOKEN_REDIR_IN || token->type == TOKEN_REDIR_OUT
			|| token->type == TOKEN_APPEND || token->type == TOKEN_HEREDOC)
		&& token->quote_type == QUOTE_NONE);
}

static t_token	*create_word_token_copy(t_token *src)
{
	t_token	*new;

	new = (t_token *)ft_malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	if (src->value)
		new->value = ft_strdup(src->value);
	else
		new->value = NULL;
	new->type = src->type;
	new->quote_type = src->quote_type;
	new->next = NULL;
	return (new);
}

static void	add_token_to_list(t_token **filtered, t_token **last, t_token *new)
{
	if (!(*filtered))
		(*filtered) = new;
	else
		(*last)->next = new;
	(*last) = new;
}

static t_token	*skip_redir_tokens(t_token *curr)
{
	curr = curr->next;
	if (curr)
		curr = curr->next;
	return (curr);
}

t_token	*filter_redirections(t_token *tokens)
{
	t_token	*filtered;
	t_token	*last;
	t_token	*curr;
	t_token	*new;

	filtered = NULL;
	last = NULL;
	curr = tokens;
	while (curr)
	{
		if (is_redir_token(curr))
			curr = skip_redir_tokens(curr);
		else if (curr->type == TOKEN_WORD)
		{
			new = create_word_token_copy(curr);
			if (!new)
				return (NULL);
			add_token_to_list(&filtered, &last, new);
			curr = curr->next;
		}
		else
			curr = curr->next;
	}
	return (filtered);
}
