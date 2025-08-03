/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar_with_quotes.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iekmen <iekmen@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 14:17:13 by iekmen            #+#    #+#             */
/*   Updated: 2025/07/28 13:30:23 by iekmen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "../../libft/libft.h"
#include <stdlib.h>

static char	*append_char_to_result(char **result, char c)
{
	char	tmp[2];

	tmp[0] = c;
	tmp[1] = '\0';
	*result = append_and_free(*result, ft_strdup(tmp));
	return (*result);
}

static char	*handle_variable_expansion(char *str, int *i, char **result,
		t_shell *shell)
{
	int		start;
	char	*varname;
	char	*value;

	if (str[*i + 1] == '\'')
	{
		(*i)++;
		return (*result);
	}
	if (ft_isalpha(str[*i + 1]) || str[*i + 1] == '_')
	{
		start = ++(*i);
		while (str[*i] && (ft_isalnum(str[*i]) || str[*i] == '_') && str[*i] != '\'' && str[*i] != '"')
			(*i)++;
		varname = ft_substr(str, start, *i - start);
		value = ft_getenv(shell->env, varname);
		ft_free(varname);
		if (value)
			*result = append_and_free(*result, ft_strdup(value));
	}
	else if (str[*i + 1] == '?')
	{
		(*i) += 2;
		*result = append_and_free(*result, ft_itoa(shell->exit_status));
	}
	else
		*result = append_char_to_result(result, str[(*i)++]);
	return (*result);
}

static int	handle_quote(int *in_single_quote, int *in_double_quote, char c,
		char **result)
{
	char	tmp[2];

	if (c == '\'' && !(*in_double_quote))
	{
		(*in_single_quote) = !(*in_single_quote);
		tmp[0] = c;
		tmp[1] = '\0';
		(*result) = append_and_free((*result), ft_strdup(tmp));
		return (1);
	}
	else if (c == '"' && !(*in_single_quote))
	{
		(*in_double_quote) = !(*in_double_quote);
		tmp[0] = c;
		tmp[1] = '\0';
		(*result) = append_and_free((*result), ft_strdup(tmp));
		return (1);
	}
	return (0);
}

static char	*process_char(char *str, char **result, t_shell *shell,
		int heredoc_flag)
{
	int	i;
	int	in_single_quote;
	int	in_double_quote;

	i = 0;
	in_single_quote = 0;
	in_double_quote = 0;
	while (str[i])
	{
		if (heredoc_flag != 1)
		{
			if (handle_quote(&in_single_quote, &in_double_quote, str[i],
					result))
			{
				i++;
				continue ;
			}
		}
		if (str[i] == '$' && str[i + 1] && !in_single_quote)
			*result = handle_variable_expansion(str, &i, result, shell);
		else
			*result = append_char_to_result(result, str[i++]);
	}
	return (*result);
}

char	*expand_dollar_with_quotes(char *str, t_shell *shell, int heredoc_flag)
{
	char	*result;

	result = ft_strdup("");
	process_char(str, &result, shell, heredoc_flag);
	ft_free(str);
	if (!result)
		return (ft_strdup(""));
	return (result);
}
