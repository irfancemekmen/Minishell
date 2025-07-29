/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_split.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 17:28:18 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/29 12:29:39 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

char	*append_and_free(char *s1, char *s2)
{
	char	*tmp;

	if (!s1 || !s2)
	{
		ft_free(s1);
		ft_free(s2);
		return (NULL);
	}
	tmp = ft_strjoin(s1, s2);
	ft_free(s1);
	ft_free(s2);
	return (tmp);
}

static void	new_token(t_raw_token raw, bool add_merge, t_token **head,
		t_token **last)
{
	t_token	*new;

	new = ft_malloc(sizeof(t_token));
	new->value = raw.value;
	new->quote_type = raw.quote_type;
	new->type = get_token_type(raw.value, raw.quote_type);
	new->next = NULL;
	new->add_merge = add_merge;
	if (!(*head))
		(*head) = new;
	else
		(*last)->next = new;
	(*last) = new;
}

t_token	*smart_tokenize(const char *s)
{
	int			i;
	bool		add_merge;
	t_token		*head;
	t_token		*last;
	t_raw_token	raw;

	head = NULL;
	last = NULL;
	i = 0;
	while (s[i])
	{
		add_merge = false;
		while (s[i] && is_space(s[i]))
			i++;
		if (!s[i])
			break ;
		raw = extract_token(s, &i, &add_merge);
		if (!raw.value)
			break ;
		new_token(raw, add_merge, &head, &last);
	}
	return (head);
}
