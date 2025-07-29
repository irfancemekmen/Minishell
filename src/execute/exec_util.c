/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_util.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 13:05:59 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/24 13:21:11 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"

void	shell_lvl(t_shell *shell)
{
	t_env	*env;
	char	*level;
	int		in_level;

	env = shell->env;
	level = ft_getenv(env, "SHLVL");
	in_level = ft_atoi(level);
	++in_level;
	level = ft_itoa(in_level);
	set_env(shell, "SHLVL", level);
}

int	double_shell(t_shell *shell)
{
	t_token	*token;
	int		i;

	token = shell->tokens;
	if (!shell || !shell->tokens || !shell->tokens->value
		|| shell->tokens->next)
		return (0);
	if (token->value[0] != '.')
		return (0);
	i = 1;
	while (token->value[i] == '/')
		i++;
	if (ft_strcmp(&token->value[i], "minishell") == 0)
		return (1);
	return (0);
}
