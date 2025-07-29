/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_split_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meaydino <meaydino@student.42kocaeli.com.t +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 18:29:17 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/25 14:31:59 by meaydino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"

static void	handle_quote_sequence(const char *s, int *i,
		t_quote_type *curr_quoted)
{
	char	quote;

	quote = s[*i];
	if (*curr_quoted == QUOTE_NONE)
	{
		if (quote == '\'')
			*curr_quoted = QUOTE_SINGLE;
		else if (quote == '"')
			*curr_quoted = QUOTE_DOUBLE;
	}
	(*i)++;
	while (s[*i] && s[*i] != quote)
		(*i)++;
	if (s[*i] == quote)
		(*i)++;
}

static void	parse_normal_chars_local(const char *s, int *i)
{
	while (s[*i] && !is_space(s[*i]) && !is_operator_char(s[*i])
		&& s[*i] != '\'' && s[*i] != '"')
		(*i)++;
}

static void	parse_complete_token(const char *s, int *i,
		t_quote_type *curr_quoted)
{
	while (s[*i] && !is_space(s[*i]) && !is_operator_char(s[*i]))
	{
		if (s[*i] == '\'' || s[*i] == '"')
			handle_quote_sequence(s, i, curr_quoted);
		else
			parse_normal_chars_local(s, i);
	}
}

static t_raw_token	extract_operator(const char *s, int *i)
{
	t_raw_token	result;
	int			start;

	start = (*i);
	if ((s[(*i)] == '<' && s[(*i) + 1] == '<')
		|| (s[(*i)] == '>' && s[(*i) + 1] == '>'))
		(*i) += 2;
	else
		(*i)++;
	result.value = ft_substr(s, start, (*i - start));
	result.quote_type = QUOTE_NONE;
	return (result);
}

t_raw_token	extract_token(const char *s, int *i, bool *add_merge)
{
	t_raw_token		result;
	t_quote_type	curr_quoted;
	int				start;

	curr_quoted = QUOTE_NONE;
	result.quote_type = QUOTE_NONE;
	while (s[*i] && is_space(s[*i]))
		(*i)++;
	if (!s[*i])
	{
		result.value = NULL;
		result.quote_type = QUOTE_NONE;
		return (result);
	}
	if (is_operator_char(s[*i]))
		return (extract_operator(s, i));
	start = (*i);
	parse_complete_token(s, i, &curr_quoted);
	if (s[*i] && !is_space(s[*i]) && !is_operator_char(s[*i]))
		*add_merge = true;
	result.value = ft_substr(s, start, *i - start);
	result.quote_type = curr_quoted;
	return (result);
}
