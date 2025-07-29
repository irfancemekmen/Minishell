/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 12:52:05 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 13:35:03 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "../libft/libft.h"
#include <stdlib.h>

static int	count_token_len(t_token *token)
{
	int	i;

	i = 0;
	while (token)
	{
		i++;
		token = token->next;
	}
	return (i);
}

char	**token_list_to_array(t_token *token)
{
	int		i;
	int		len;
	char	**argv;

	i = 0;
	len = count_token_len(token);
	argv = ft_malloc(sizeof(char *) * (len + 1));
	if (!argv)
		return (NULL);
	while (token)
	{
		if (token->value && token->value[0] != '\0')
			argv[i++] = ft_strdup(token->value);
		token = token->next;
	}
	argv[i] = NULL;
	return (argv);
}

static int	env_size(t_env *env)
{
	int	i;

	i = 0;
	while (env)
	{
		i++;
		env = env->next;
	}
	return (i);
}

char	**env_list_to_envp(t_env *env)
{
	int		i;
	char	*tmp;
	char	**envp;
	int		count;

	count = env_size(env);
	i = 0;
	envp = ft_malloc(sizeof(char *) * (count + 1));
	if (!envp)
		return (NULL);
	while (env)
	{
		tmp = ft_strjoin(env->name, "=");
		envp[i] = ft_strjoin(tmp, env->value);
		ft_free(tmp);
		env = env->next;
		i++;
	}
	envp[i] = NULL;
	return (envp);
}

char	*get_env_value(t_env *env, char *name)
{
	if (!name || !env)
		return (NULL);
	while (env)
	{
		if (ft_strlen(env->name) == ft_strlen(name) && ft_strcmp(env->name,
				name) == 0)
			return (env->value);
		env = env->next;
	}
	return (NULL);
}
