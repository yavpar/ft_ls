/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:42 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:15 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

static void	setflag(char flag, int *_flag, t_input_data *input)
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
		c = input->_flags[i];
		i++;
	}
	if (c != flag)
		input->_flags[i] = flag;
}

static void	addflag(char *token, t_input_data *input)
{
	while (*token && input->is_error == FALSE)
	{
		if (*token == 'l')
			setflag('l', &input->is_l, input);
		else if (*token == 'r')
			setflag('r', &input->is_r, input);
		else if (*token == 'a')
			setflag('a', &input->is_a, input);
		else if (*token == 'R')
			setflag('R', &input->is_R, input);
		else if (*token == 't')
			setflag('t', &input->is_t, input);
		else
		{
			parse_error(4, ERR_OPT, token, "\n", ERR_USAGE);
			input->is_error = TRUE;
		}
		token++;
	}
}

// agregar los path con ':' como separador path1:path2:path3 luego se llama con la funcion 'split_args(':')' 
static void	adddir(char *token, t_input_data *input)
{
	char	*temp;

	if (!input->_root_paths)
	{
		input->_root_paths = ft_strjoin("", token);
		if (input->_root_paths == NULL)
		{
			parse_error(3, PROG_NAME, ": memory exhausted", "\n");
			input->is_error = TRUE;
		}
	}
	else
	{
		temp = ft_strnjoin(3, input->_root_paths, ":", token);
		if (!temp)
		{
			parse_error(3, PROG_NAME, ": memory exhausted", "\n");
			input->is_error = TRUE;
			return ;
		}
		free(input->_root_paths);
		input->_root_paths = temp;
	}
}

/*
**  handle_arg — clasifica un argumento: flag o ruta.
**  is_flag valida TODOS los caracteres antes de que addFlag active
**  ninguno, para no dejar el struct a medio rellenar si uno falla.
*/
static void	handle_arg(char *token, t_input_data *input)
{
	if (*token == '-')
	{
		if (is_flag(token + 1, input) == TRUE)
			addflag(token + 1, input);
	}
	else
		adddir(token, input);
}

int	parse_input(char **av, t_input_data *input)
{
	int	i;

	input->is_error = FALSE;
	i = 1;
	while (av[i] && input->is_error == FALSE)
	{
		handle_arg(av[i], input);
		i++;
	}
	if (input->is_error == TRUE)
		return (FALSE);
	input->_paths = ft_split_arg(input->_root_paths, ':');
	if (input->_root_paths && !input->_paths)
	{
		input->is_error = TRUE;
		return (parse_error(2, PROG_NAME, ": memory exhausted\n"));
	}
	return (TRUE);
}
