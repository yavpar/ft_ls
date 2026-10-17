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

/************************** */
/*      FOR PARSING         */
/************************** */

// static void print_parse(t_input_data *input)
// {
//     ft_printf("programa: %s\n", PROG_NAME);
//     ft_printf("flags: ");
//     if (input->is_flag)
//         ft_printf("%s\n", input->_flags);
//     else
//         ft_printf("No Flags\n");
//     ft_printf("file(s): ");
//     if (input->_paths)
//     {
//         int i = 0;
//         while (input->_paths[i])
//         {
//             ft_printf("%s ", input->_paths[i]);
//             i++;
//         }
//         ft_printf("\n\n\n");
//     }
//     else
//         ft_printf(".\n\n\n");
// }

static int parse_error(int n, char *str, ...)
{
	va_list arg;
	int i;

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

static void setflag(char flag, int *_flag, t_input_data *input)
{
    int i;
    char c;

	i = 0;
    *_flag = TRUE;
    input->is_flag = TRUE;
    while ((c = input->_flags[i]) != 0)
    {
        if (c == flag)
            break;
        i++;
    }
    if (c != flag)
        input->_flags[i] = flag;
}

 static void addFlag(char *token, t_input_data *input)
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
static void addDir(char *token, t_input_data *input)
{
    char        *temp;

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

int is_flag(const char *token, t_input_data  *input)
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
			addFlag(token + 1, input);
	}
	else
		addDir(token, input);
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

// int parse_input(char **av, t_input_data *input)
// {
//     int i;
//     char *token;

//     input->is_error = FALSE;
//     i = 1;
//     while (av[i] && input->is_error == FALSE)
//     {
//         token = av[i];
//         if (*token == '-')
//         {
// 			if (is_flag(token + 1, input) == TRUE)
// 				addFlag(token + 1, input);
//         }
//         else
//             addDir(token, input); 
//         i++;
//     }
//     if (input->is_error == TRUE)
//         return (FALSE);
//     input->_paths = ft_split_arg(input->_root_paths, ':');
//     if (input->_root_paths && !input->_paths)
//     {
//         input->is_error = TRUE;
//         return (parse_error(2, PROG_NAME, ": memory exhausted\n"));
//     }
//     return (TRUE);
// }
