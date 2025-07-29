/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_util.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 17:30:43 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/27 17:22:05 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

static char	*handle_tilde_expansion(char *val, t_env *env)
{
	char	*home;
	char	*rest;

	home = ft_getenv(env, "HOME");
	if (home)
	{
		if (ft_strlen(val) == 1)
		{
			ft_free(val);
			val = ft_strdup(home);
		}
		else if (val[1] == '/')
		{
			rest = ft_substr(val, 1, ft_strlen(val) - 1);
			ft_free(val);
			val = ft_strjoin(home, rest);
			ft_free(rest);
		}
	}
	return (val);
}

static char	*process_quoted_token(char *val, t_shell *shell, t_token *token,
		int heredoc_flag)
{
	val = expand_dollar_with_quotes(val, shell, heredoc_flag);
	if (!val)
		return (NULL);
	if (heredoc_flag != 1)
		val = remove_quotes(val);
	if (val[0] == '~' && token->quote_type == QUOTE_NONE && heredoc_flag != 1)
		val = handle_tilde_expansion(val, shell->env);
	return (val);
}

char	*expand_token(t_token *token, t_shell *shell, int heredoc_flag)
{
	char	*val;

	val = ft_strdup(token->value);
	if (token->quote_type == QUOTE_SINGLE)
	{
		val = remove_quotes(val);
		return (val);
	}
	if (token->quote_type == QUOTE_DOUBLE || token->quote_type == QUOTE_NONE)
		val = process_quoted_token(val, shell, token, heredoc_flag);
	return (val);
}

static void	remove_quotes_2(int *in_quote, char *str, char **result)
{
	int		i;
	int		j;
	char	curr_quote;

	i = 0;
	j = 0;
	while (str[i])
	{
		if (!*in_quote && (str[i] == '\'' || str[i] == '"'))
		{
			*in_quote = 1;
			curr_quote = str[i++];
		}
		else if (*in_quote && str[i] == curr_quote)
		{
			*in_quote = 0;
			curr_quote = 0;
			i++;
		}
		else
			(*result)[j++] = str[i++];
	}
	(*result)[j] = '\0';
}

char	*remove_quotes(char *str)
{
	char	*result;
	int		in_quote;

	if (!str)
		return (str);
	result = ft_malloc(ft_strlen(str) + 1);
	in_quote = 0;
	remove_quotes_2(&in_quote, str, &result);
	ft_free(str);
	return (result);
}
