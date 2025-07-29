/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_print.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 16:31:36 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/24 16:31:37 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"

t_export	*add_export_list(char *str, t_export *exp)
{
	t_export	*tmp;
	t_export	*head;

	tmp = (t_export *)ft_malloc(sizeof(t_export));
	tmp->name = ft_strdup(str);
	tmp->next = NULL;
	if (exp == NULL)
		return (tmp);
	head = exp;
	while (exp)
	{
		if (exp->name)
		{
			if (ft_strcmp(exp->name, str) != 0)
			{
				while (exp->next)
					exp = exp->next;
				exp->next = tmp;
			}
		}
		exp = exp->next;
	}
	return (head);
}
