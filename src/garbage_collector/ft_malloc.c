/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 18:08:54 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 17:04:12 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdio.h>
#include <stdlib.h>

t_malloc	**ptr_struct(void)
{
	static t_malloc	*ptr = NULL;

	return (&ptr);
}

void	free_list(void)
{
	t_malloc	*tmp;
	t_malloc	**list;

	list = ptr_struct();
	while (*list)
	{
		tmp = *list;
		*list = (*list)->next;
		free(tmp->ptr);
		free(tmp);
	}
}

static void	handle_malloc_error(void *ptr)
{
	printf("Memory allocation failed\n");
	free(ptr);
	free_list();
	exit(EXIT_FAILURE);
}

void	gc_add_list(void *ptr)
{
	t_malloc	*new;
	t_malloc	*tmp;
	t_malloc	**list;

	if (!ptr)
	{
		printf("Memory allocation failed\n");
		free_list();
		exit(EXIT_FAILURE);
	}
	list = ptr_struct();
	new = (t_malloc *)ft_calloc(sizeof(t_malloc), 1);
	if (!new)
		handle_malloc_error(ptr);
	new->ptr = ptr;
	new->next = NULL;
	if (!*list)
	{
		*list = new;
		return ;
	}
	tmp = *list;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

void	*ft_malloc(unsigned int size)
{
	void	*ptr;

	ptr = ft_calloc(size, 1);
	if (!ptr)
	{
		printf("Memory allocation failed\n");
		free_list();
		exit(1);
	}
	gc_add_list(ptr);
	return (ptr);
}
