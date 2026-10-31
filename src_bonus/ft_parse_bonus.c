/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:47 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:50 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

/*
**  addflag2 — los 7 flags propios del bonus.
**  Separada de addflag por el limite de 25 lineas. El ultimo else no
**  comprueba 'G': is_flag ya garantizo que el caracter es valido y
**  los otros once quedaron descartados.
*/
static void	addflag2(char *token, t_input_data *input)
{
	if (*token == 'u')
		setflag('u', &input->is_u, input);
	else if (*token == 'g')
		setflag('g', &input->is_g, input);
	else if (*token == 'f')
		setflag('f', &input->is_f, input);
	else if (*token == 'd')
		setflag('d', &input->is_d, input);
	else if (*token == 'i')
		setflag('i', &input->is_i, input);
	else if (*token == 'h')
		setflag('h', &input->is_h, input);
	else
		setflag('G', &input->is_no_group, input);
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
			setflag('R', &input->is_rec, input);
		else if (*token == 't')
			setflag('t', &input->is_t, input);
		else
			addflag2(token, input);
		token++;
	}
}

// agregar los path con ':' como separador path1:path2:path3
// luego se llama con la funcion 'split_args(':')'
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
**  handle_arg — clasifica un argumento: --color, flag o ruta.
**  --color se intercepta ANTES del guion: is_flag rechazaria la 'c'
**  de "-color". ft_strncmp con 8 incluye el '\0', asi que exige
**  coincidencia exacta.
*/
static void	handle_arg(char *token, t_input_data *input)
{
	if (ft_strncmp(token, "--color", 8) == 0)
		input->is_color = TRUE;
	else if (*token == '-')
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
	if (input->is_g)
		input->is_l = TRUE;
	input->_paths = ft_split_arg(input->_root_paths, ':');
	if (input->_root_paths && !input->_paths)
	{
		input->is_error = TRUE;
		return (parse_error(2, PROG_NAME, ": memory exhausted\n"));
	}
	return (TRUE);
}
