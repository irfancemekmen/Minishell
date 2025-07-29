/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 13:25:13 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 17:03:56 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include <readline/history.h>
#include <stdlib.h>

void	ft_free(void *ptr)
{
	t_malloc	**list;
	t_malloc	*current;
	t_malloc	*prev;

	if (!ptr)
		return ;
	list = ptr_struct();
	current = *list;
	prev = NULL;
	while (current)
	{
		if (current->ptr == ptr)
		{
			if (prev)
				prev->next = current->next;
			else
				*list = current->next;
			free(current->ptr);
			free(current);
			return ;
		}
		prev = current;
		current = current->next;
	}
}

int	return_status(t_shell *shell, int code)
{
	shell->exit_status = code;
	return (code);
}

void	cleanup_shell(t_shell *shell)
{
	if (!shell)
		return ;
	free_list();
	clear_history();
}
