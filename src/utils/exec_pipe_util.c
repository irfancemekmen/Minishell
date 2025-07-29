/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe_util.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 12:30:30 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/24 14:40:55 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <unistd.h>

void	handle_child_process_2(int i, int num_pipes, int *pipefd)
{
	if (i < num_pipes)
	{
		close(pipefd[0]);
		dup2(pipefd[1], STDOUT_FILENO);
		close(pipefd[1]);
	}
}

t_token	*copy_token_sublist(t_token *start, t_token *end)
{
	t_token	*head;

	head = NULL;
	while (start && start != end)
	{
		add_token(&head, create_token(start->value, start->type));
		start = start->next;
	}
	return (head);
}
