/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_split.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 17:32:22 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 17:25:43 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdio.h>
#include <stdlib.h>

static t_token	*new_token_func(char *str, int start, int i)
{
	t_token	*new_token;

	new_token = (t_token *)ft_malloc(sizeof(t_token));
	new_token->value = ft_substr(str, start, i - start);
	new_token->type = get_token_type(new_token->value, QUOTE_NONE);
	new_token->quote_type = QUOTE_NONE;
	new_token->add_merge = false;
	new_token->next = NULL;
	return (new_token);
}

static void	space_loop(char *str, t_token **head)
{
	int		i;
	int		start;
	t_token	*new_token;
	t_token	*last;

	i = 0;
	last = NULL;
	while (str[i])
	{
		while (str[i] && is_space(str[i]))
			i++;
		if (!str[i])
			break ;
		start = i;
		while (str[i] && !is_space(str[i]))
			i++;
		new_token = new_token_func(str, start, i);
		struct_util(head, &last, new_token);
	}
}

static t_token	*split_token_by_spaces(t_token *token)
{
	char	*str;
	t_token	*head;
	t_token	*next_token;
	t_token	*last;

	if (!token || !token->value || token->quote_type != QUOTE_NONE)
		return (token);
	str = token->value;
	next_token = token->next;
	head = NULL;
	space_loop(str, &head);
	ft_free(token->value);
	ft_free(token);
	if (head)
	{
		last = head;
		while (last->next)
			last = last->next;
		last->next = next_token;
	}
	return (head);
}

static void	process_word_token(t_token **head, t_token **prev, t_token *curr,
		t_token **last_split)
{
	t_token	*split_tokens;

	split_tokens = split_token_by_spaces(curr);
	if (split_tokens)
	{
		if ((*prev))
			(*prev)->next = split_tokens;
		else
			*head = split_tokens;
		(*last_split) = split_tokens;
		while ((*last_split)->next)
			(*last_split) = (*last_split)->next;
		(*prev) = (*last_split);
	}
	else
	{
		if ((*prev))
			(*prev)->next = curr->next;
		else
			(*head) = curr->next;
	}
}

void	word_split_tokens(t_token **head)
{
	t_token	*curr;
	t_token	*prev;
	t_token	*next;
	t_token	*last_split;

	curr = *head;
	prev = NULL;
	last_split = NULL;
	while (curr)
	{
		next = curr->next;
		if (curr->type == TOKEN_WORD && curr->quote_type == QUOTE_NONE)
		{
			process_word_token(head, &prev, curr, &last_split);
			if (last_split)
				curr = last_split->next;
			else
				curr = next;
		}
		else
		{
			prev = curr;
			curr = next;
		}
	}
}
