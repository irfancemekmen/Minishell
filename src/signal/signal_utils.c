/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 18:08:31 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/24 13:06:26 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <readline/readline.h>

void	handle_prompt(int signal)
{
	g_signal = signal;
	ft_putendl_fd("", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	handle_sigquit(int signal)
{
	g_signal = signal;
	ft_putendl_fd("Quit (core dumped)", 1);
	rl_replace_line("", 0);
}

void	handle_exec(int signal)
{
	g_signal = signal;
	ft_putendl_fd("", 1);
}

void	handle_heredoc_sig(int signal)
{
	g_signal = signal;
	rl_replace_line("", 0);
	rl_done = 1;
}
