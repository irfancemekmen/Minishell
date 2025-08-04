/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 13:51:29 by iekmen            #+#    #+#             */
/*   Updated: 2025/08/04 17:45:31 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdio.h>
#include <stdlib.h>

static int	have_env(t_env *env, char *name, char *value, int flag)
{
	t_env	*head;

	head = env;
	while (env)
	{
		if (env->name)
		{
			if (ft_strcmp(env->name, name) == 0)
				break ;
		}
		env = env->next;
	}
	if (flag == 0 && env != NULL)
	{
		if (env)
		{
			env->value = value;
			env = head;
			return (1);
		}
	}
	env = head;
	if (flag == 1 && env != NULL)
		return (1);
	return (0);
}

static t_env	*add_new_env(t_env *env, char *name, char *value)
{
	t_env	*head;
	t_env	*tmp;

	head = env;
	if (env)
	{
		while (env->next)
			env = env->next;
	}
	tmp = (t_env *)ft_malloc(sizeof(t_env));
	tmp->name = name;
	tmp->value = value;
	tmp->next = NULL;
	if (!env)
		return (tmp);
	env->next = tmp;
	env = head;
	return (env);
}

static t_env	*add_export(char *str, t_env *env, int flag)
{
	t_env	*turn;
	char	*name;
	char	*value;

	name = env_name(str);
	if (flag == 1)
	{
		value = env_value(str);
		if (env && have_env(env, name, value, 0))
			return (env);
	}
	else
	{
		value = NULL;
		if (env && have_env(env, name, value, 1))
			return (env);
	}
	turn = add_new_env(env, name, value);
	return (turn);
}

static int	is_invalid_export(char *str)
{
	int	i;

	if (str[0] >= '0' && str[0] <= '9')
		return (1);
	i = 0;
	while (str[i])
	{
		if (str[i] == '=')
		{
			i++;
			break ;
		}
		else if (!ft_isalnum(str[i]) && str[i] != '_' && str[i] != '$')
			return (1);
		i++;
	}
	return (0);
}

int	ft_export(t_shell *shell, t_token *cmd)
{
	cmd = cmd->next;
	if (!cmd)
	{
		print_export_vars(shell->env, shell->exp);
		return (0);
	}
	shell->exit_status = 0;
	while (cmd)
	{
		if (is_invalid_export(cmd->value))
			print_invalid_export(cmd->value, shell);
		else if (!ft_strchr(cmd->value, '='))
		{
			shell->env = add_export(cmd->value, shell->env, 0);
			shell->exp = add_export_list(cmd->value, shell->exp);
		}
		else
			shell->env = add_export(cmd->value, shell->env, 1);
		cmd = cmd->next;
	}
	return (shell->exit_status);
}
