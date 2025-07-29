/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset_util.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 16:24:29 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 13:35:30 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

static void	remove_env_2(t_env **env, t_env *remove)
{
	*env = remove->next;
	ft_free(remove->name);
	if (remove->value)
		ft_free(remove->value);
	ft_free(remove);
	return ;
}

static void	remove_env(t_env **env, t_env *remove)
{
	t_env	*curr;
	t_env	*prev;

	if (!env || !*env || !remove)
		return ;
	if (*env == remove)
	{
		remove_env_2(env, remove);
		return ;
	}
	curr = *env;
	prev = NULL;
	while (curr && curr != remove)
	{
		prev = curr;
		curr = curr->next;
	}
	if (curr)
	{
		prev->next = curr->next;
		ft_free(curr->name);
		if (curr->value)
			ft_free(curr->value);
		ft_free(curr);
	}
}

static t_env	*find_env(t_env *env, char *name)
{
	t_env	*current;

	current = env;
	while (current)
	{
		if (ft_strcmp(current->name, name) == 0)
			return (current);
		current = current->next;
	}
	return (NULL);
}

int	unset_env(t_env **env, char *value)
{
	t_env	*remove;

	if (!env || !*env || !value)
		return (0);
	remove = find_env(*env, value);
	if (remove)
	{
		remove_env(env, remove);
		return (1);
	}
	return (0);
}
