/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fds_restore.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 12:57:21 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/24 12:57:22 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include <unistd.h>

void	save_std_fds(t_stdio_backup *backup)
{
	backup->stdin_fd = dup(STDIN_FILENO);
	backup->stdout_fd = dup(STDOUT_FILENO);
}

void	restore_std_fds(t_stdio_backup *backup)
{
	dup2(backup->stdin_fd, STDIN_FILENO);
	dup2(backup->stdout_fd, STDOUT_FILENO);
	close(backup->stdin_fd);
	close(backup->stdout_fd);
}
