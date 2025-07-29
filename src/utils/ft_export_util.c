/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_util.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 13:45:03 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 13:35:13 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdio.h>
#include <stdlib.h>

static int	exp_env_comp(char *exp_name, t_env *env)
{
	while (env)
	{
		if (ft_strcmp(exp_name, env->name) == 0)
			return (1);
		env = env->next;
	}
	return (0);
}

static int	count_env(t_env *env, t_export *exp)
{
	int	count;

	count = 0;
	while (exp)
	{
		if (!exp_env_comp(exp->name, env))
			count++;
		exp = exp->next;
	}
	while (env)
	{
		count++;
		env = env->next;
	}
	return (count);
}

static void	ft_sorted_env(t_env **sorted_env, int count)
{
	t_env	*tmp;
	int		i;
	int		j;

	i = 0;
	while (i < count - 1)
	{
		j = 0;
		while (j < count - 1)
		{
			if (ft_strcmp(sorted_env[j]->name, sorted_env[j + 1]->name) > 0)
			{
				tmp = sorted_env[j];
				sorted_env[j] = sorted_env[j + 1];
				sorted_env[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	print_sorted_env(t_env **sorted_env, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		printf("declare -x %s", sorted_env[i]->name);
		if (sorted_env[i]->value)
			printf("=\"%s\"\n", sorted_env[i]->value);
		else
			printf("\n");
		i++;
	}
}

void	print_export_vars(t_env *env, t_export *exp)
{
	t_env	**sorted_env;
	int		count;
	int		i;

	count = count_env(env, exp);
	sorted_env = ft_malloc(sizeof(t_env *) * count);
	i = 0;
	while (exp)
	{
		if (!exp_env_comp(exp->name, env))
		{
			sorted_env[i] = ft_malloc(sizeof(t_env));
			sorted_env[i]->name = exp->name;
			sorted_env[i++]->value = NULL;
		}
		exp = exp->next;
	}
	while (env)
	{
		sorted_env[i++] = env;
		env = env->next;
	}
	ft_sorted_env(sorted_env, count);
	print_sorted_env(sorted_env, count);
	ft_free(sorted_env);
}
