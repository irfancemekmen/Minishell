/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 16:22:44 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 16:53:55 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static int	is_numeric(const char *str)
{
	int	i;

	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

static void	str_pos_neg(char c, int *sign, int *i)
{
	if (c == '+' || c == '-')
	{
		if (c == '-')
			(*sign) = -1;
		(*i)++;
	}
}

static int	is_str_overflow(const char *str)
{
	int					i;
	int					sign;
	unsigned long long	num;
	unsigned long long	max;

	i = 0;
	sign = 1;
	num = 0;
	max = LLONG_MAX;
	str_pos_neg(str[i], &sign, &i);
	if (!str[i])
		return (1);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (1);
		num = num * 10 + (str[i] - '0');
		if ((sign == 1 && num > max) || (sign == -1 && num > max + 1ULL))
			return (1);
		i++;
	}
	return (0);
}

static void	exit_with_error(char *value)
{
	printf("exit\n");
	ft_putstr_fd("exit: ", 2);
	ft_putstr_fd(value, 2);
	ft_putstr_fd(": numeric argument required\n", 2);
	free_list();
	exit(2);
}

int	ft_exit(t_token *cmd)
{
	int	exit_code;

	exit_code = 0;
	if (!cmd->next)
	{
		printf("exit\n");
		free_list();
		exit(0);
	}
	if (!is_numeric(cmd->next->value) || is_str_overflow(cmd->next->value))
		exit_with_error(cmd->next->value);
	if (cmd->next->next)
	{
		printf("exit\n");
		ft_putstr_fd("exit: too many arguments\n", 2);
		return (1);
	}
	exit_code = ft_atoi(cmd->next->value);
	printf("exit\n");
	free_list();
	exit(exit_code % 256);
}
