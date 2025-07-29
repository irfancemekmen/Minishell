/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 16:22:35 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/24 16:22:37 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "../libft/libft.h"
#include <stdio.h>

int	ft_env(t_shell *shell)
{
	t_env	*env;
	t_token	*token;

	token = shell->tokens;
	env = shell->env;
	if (token->next && token->next->type == TOKEN_WORD)
	{
		ft_putstr_fd("env: '", 2);
		ft_putstr_fd(token->next->value, 2);
		ft_putendl_fd("': No such file or directory", 2);
		return (127);
	}
	while (env)
	{
		if (env->value)
			printf("%s=%s\n", env->name, env->value);
		env = env->next;
	}
	shell->exit_status = 0;
	return (0);
}
