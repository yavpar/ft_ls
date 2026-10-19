/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse_utils_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 12:00:00 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/19 12:00:00 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

/*
**  is_flag — valida TODOS los caracteres antes de activar ninguno.
**  Asi un token como "-lx" no deja is_l activado antes de fallar en
**  la 'x'. El bonus acepta 5 flags del mandatory mas 7 propios.
*/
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
		if (!ft_strchr("larRtugfdihG", token[i]))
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

void	setflag(char flag, int *_flag, t_input_data *input)
{
	int		i;
	char	c;

	i = 0;
	*_flag = TRUE;
	input->is_flag = TRUE;
	c = input->_flags[i];
	while (c != 0)
	{
		if (c == flag)
			break ;
		i++;
		c = input->_flags[i];
	}
	if (c != flag)
		input->_flags[i] = flag;
}
