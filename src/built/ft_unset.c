/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 13:01:45 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/28 12:30:24 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdio.h>
#include <stdlib.h>

static t_export	*find_exp(t_export *exp, char *name)
{
	t_export	*curr;

	curr = exp;
	while (curr)
	{
		if (ft_strcmp(curr->name, name) == 0)
			return (curr);
		curr = curr->next;
	}
	return (NULL);
}

static void	remove_exp(t_export **exp, t_export *remove)
{
	t_export	*curr;
	t_export	*prev;

	if (!exp || !*exp || !remove)
		return ;
	if (*exp == remove)
	{
		*exp = remove->next;
		return ;
	}
	curr = *exp;
	prev = NULL;
	while (curr && curr != remove)
	{
		prev = curr;
		curr = curr->next;
	}
	if (curr)
	{
		prev->next = curr->next;
	}
}

int	unset_export(t_export **exp, char *name)
{
	t_export	*remove;

	if (!exp || !*exp || !name)
		return (0);
	remove = find_exp(*exp, name);
	if (remove)
	{
		remove_exp(exp, remove);
		return (1);
	}
	return (0);
}

int	ft_unset(t_shell *shell, t_token *cmd)
{
	cmd = cmd->next;
	if (!cmd)
		return (0);
	while (cmd)
	{
		unset_env(&(shell->env), cmd->value);
		unset_export(&(shell->exp), cmd->value);
		cmd = cmd->next;
	}
	return (0);
}
