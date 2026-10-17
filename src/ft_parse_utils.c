/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 19:14:01 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/17 19:14:18 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

int	is_flag(const char *token, t_input_data *input)
{
	int	i;

	i = 0;
	if (!token || token[i] == '\0' || token[i] == '-')
	{
		parse_error(4, ERR_OPT, token, "\n", ERR_USAGE);
		input->is_error = TRUE;
		return (FALSE);
	}
	while (token[i])
	{
		if (!ft_strchr("larRt", token[i]))
		{
			parse_error(4, ERR_OPT, &token[i], "\n", ERR_USAGE);
			input->is_error = TRUE;
			return (FALSE);
		}
		i++;
	}
	return (TRUE);
}

int	parse_error(int n, char *str, ...)
{
	va_list	arg;
	int		i;

	va_start(arg, str);
	i = 0;
	ft_putstr_fd(C_RED, STDERR_FILENO);
	while (i < n)
	{
		if (i == 0)
			ft_putstr_fd(str, STDERR_FILENO);
		else
			ft_putstr_fd(va_arg(arg, char *), STDERR_FILENO);
		i++;
	}
	ft_putstr_fd(C_RESET, STDERR_FILENO);
	va_end(arg);
	return (FALSE);
}
