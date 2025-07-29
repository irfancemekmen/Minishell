/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 13:50:14 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/28 13:05:31 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"

void	print_invalid_export(char *value, t_shell *shell)
{
	ft_putstr_fd("minishell: export: '", 2);
	ft_putstr_fd(value, 2);
	ft_putendl_fd("': not a valid identifier", 2);
	shell->exit_status = 1;
}

char	*env_name(char *env)
{
	char	*tmp_env;
	int		i;
	int		j;

	i = 0;
	while (env[i] && (env[i] != '='))
		i++;
	tmp_env = ft_malloc(i + 1);
	j = 0;
	while (j < i)
	{
		tmp_env[j] = env[j];
		j++;
	}
	tmp_env[j] = '\0';
	return (tmp_env);
}

char	*env_value(char *env)
{
	char	*tmp_env;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (env[i] && (env[i] != '='))
		i++;
	i++;
	while (env[j + i])
		j++;
	tmp_env = ft_malloc(j + 1);
	j = 0;
	while (env[i])
		tmp_env[j++] = env[i++];
	tmp_env[j] = '\0';
	return (tmp_env);
}
