/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 18:09:10 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 18:06:17 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

void	struct_util(t_token **head, t_token **last, t_token *new_token)
{
	if (!(*head))
	{
		(*head) = new_token;
		(*last) = new_token;
	}
	else
	{
		(*last)->next = new_token;
		(*last) = (*last)->next;
	}
}

void	remove_empty_tokens(t_token **head)
{
	t_token	*curr;
	t_token	*prev;
	t_token	*tmp;

	curr = *head;
	prev = NULL;
	while (curr)
	{
		if (curr->value == NULL)
		{
			tmp = curr;
			if (prev)
				prev->next = curr->next;
			else
				*head = curr->next;
			curr = curr->next;
			ft_free(tmp);
			continue ;
		}
		prev = curr;
		curr = curr->next;
	}
}

void	expand_variables(t_shell *shell)
{
	int		heredoc_expand;
	t_token	*tokens;
	char	*expanded;

	heredoc_expand = 0;
	tokens = shell->tokens;
	while (tokens)
	{
		if (tokens->type == TOKEN_HEREDOC)
			heredoc_expand = 1;
		if (tokens->type == TOKEN_WORD && heredoc_expand != 1)
		{
			expanded = expand_token(tokens, shell, heredoc_expand);
			ft_free(tokens->value);
			tokens->value = expanded;
		}
		else
			tokens->value = remove_quotes(tokens->value);
		tokens = tokens->next;
	}
	remove_empty_tokens(&shell->tokens);
	word_split_tokens(&shell->tokens);
}
