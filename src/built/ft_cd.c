/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 16:19:27 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/29 12:48:39 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdio.h>
#include <unistd.h>

static int	ft_cd_util(t_token *cmd, t_shell *shell, char **path)
{
	if (!cmd->next)
	{
		(*path) = ft_getenv(shell->env, "HOME");
		if (!(*path))
		{
			ft_putendl_fd("cd: HOME not set", 2);
			shell->exit_status = 1;
			return (1);
		}
	}
	else if (cmd->next->next)
	{
		ft_putendl_fd("cd: too many arguments", 2);
		shell->exit_status = 1;
		return (1);
	}
	else
		(*path) = cmd->next->value;
	return (0);
}

static int	cwd_control(t_shell *shell, char *cwd)
{
	if (getcwd(cwd, 4096) == NULL)
	{
		ft_putstr_fd("cd: error retrieving current directory: ", 2);
		ft_putstr_fd("getcwd: cannot access parent directories: ", 2);
		ft_putendl_fd("No such file or directory", 2);
		shell->exit_status = 1;
		return (1);
	}
	set_env(shell, "PWD", cwd);
	return (0);
}

int	ft_cd(t_token *cmd, t_shell *shell)
{
	char	*path;
	char	*old_pwd;
	t_env	*env_list;
	char	cwd[4096];

	env_list = shell->env;
	if (ft_cd_util(cmd, shell, &path))
		return (1);
	old_pwd = ft_getenv(env_list, "PWD");
	if (old_pwd)
		set_env(shell, "OLDPWD", old_pwd);
	if (chdir(path) != 0)
	{
		perror("cd");
		shell->exit_status = 1;
		return (1);
	}
	if (cwd_control(shell, cwd))
		return (1);
	shell->exit_status = 0;
	return (0);
}
