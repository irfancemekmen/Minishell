/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_merge.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 13:00:25 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 13:34:42 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

t_token	*merge_adjacent_words(t_token *tokens)
{
	t_token	*current;
	t_token	*next;
	char	*merged_value;

	current = tokens;
	while (current && current->next)
	{
		if (current->add_merge == true)
		{
			next = current->next;
			merged_value = ft_strjoin(current->value, next->value);
			ft_free(current->value);
			current->value = merged_value;
			current->add_merge = next->add_merge;
			if (current->quote_type == QUOTE_NONE
				&& current->next->quote_type != QUOTE_NONE)
				current->quote_type = next->quote_type;
			current->next = next->next;
			ft_free(next->value);
			ft_free(next);
		}
		else
			current = current->next;
	}
	return (tokens);
}
