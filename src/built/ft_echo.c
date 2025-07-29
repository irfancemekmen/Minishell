/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 16:21:13 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/24 16:22:00 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <unistd.h>

static int	flag_ctrl(t_token *arg, int *newline)
{
	int	i;

	while (arg && arg->value && ft_strncmp(arg->value, "-n",
			ft_strlen("-n")) == 0)
	{
		i = 2;
		while (arg->value[i] == 'n')
			i++;
		if (arg->value[i] != '\0')
			break ;
		*newline = 1;
		return (1);
	}
	return (0);
}

int	ft_echo(t_token *cmd, t_shell *shell)
{
	t_token	*arg;
	int		newline;

	newline = 0;
	arg = cmd->next;
	if (!arg)
	{
		write(1, "\n", 1);
		shell->exit_status = 0;
		return (0);
	}
	while (flag_ctrl(arg, &newline))
		arg = arg->next;
	while (arg)
	{
		ft_putstr_fd(arg->value, 1);
		if (arg->next)
			write(1, " ", 1);
		arg = arg->next;
	}
	if (!newline)
		write(1, "\n", 1);
	shell->exit_status = 0;
	return (0);
}
