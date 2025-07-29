/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 18:08:37 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/24 13:04:30 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include <readline/readline.h>
#include <signal.h>

int			g_signal = 0;

static int	randomfuncc(void)
{
	return (0);
}

void	set_signal_handler(int type)
{
	g_signal = 0;
	if (type == 0)
	{
		rl_event_hook = NULL;
		signal(SIGQUIT, SIG_IGN);
		signal(SIGINT, handle_prompt);
	}
	else if (type == 1)
	{
		rl_event_hook = NULL;
		signal(SIGQUIT, handle_sigquit);
		signal(SIGINT, handle_exec);
	}
	else if (type == 2)
	{
		rl_event_hook = randomfuncc;
		signal(SIGQUIT, SIG_IGN);
		signal(SIGINT, handle_heredoc_sig);
	}
	else if (type == 3)
	{
		signal(SIGQUIT, SIG_IGN);
		signal(SIGINT, SIG_IGN);
	}
}
