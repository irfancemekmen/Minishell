/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_split_util.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 12:17:25 by iekmen            #+#    #+#             */
/*   Updated: 2025/08/04 16:31:38 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "../libft/libft.h"
#include <stdlib.h>

int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f'
		|| c == '\r');
}

int	is_operator_char(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

void	parse_normal_chars(const char *s, int *i)
{
	while (s[*i] && !is_space(s[*i]) && !is_operator_char(s[*i])
		&& s[*i] != '\'' && s[*i] != '"')
		(*i)++;
}

void	safe_exit(int status)
{
	free_list();
	exit(status);
}
