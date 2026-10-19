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

int parse_error(int n, char *str, ...)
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

static void setflag(char flag, int *_flag, t_input_data *input)
{
    int i = 0;
    char c;

    *_flag = TRUE;// true el is_[lrtR][gfuidhG]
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

static void addFlag2(char *token, t_input_data *input)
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
	else if (*token == 'G')
		setflag('G', &input->is_G, input);
    else
        input->is_error = TRUE;
}
// static void addFlag2(char *token, t_input_data *input)
// {
//         if (*token == 'd')
//             setflag('d', &input->is_d, input);
//         else if (*token == 'i')
//             setflag('i', &input->is_i, input);
//         else if (*token == 'h')
//             setflag('h', &input->is_h, input);
//         else if (*token == 't')
//             setflag('t', &input->is_t, input);
//         else if (*token == 'G')
//             setflag('G', &input->is_G, input);
//         else 
//         {
//             input->_strrno = ft_strnjoin(4, ERR_OPT, token, "\n", ERR_USAGE);
//             input->is_error = TRUE;
//         }
// }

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
			setflag('R', &input->is_rec, input);
		else if (*token == 't')
			setflag('t', &input->is_t, input);
		else
			addFlag2(token, input);
		token++;
	}
}
// static void addFlag(char *token, t_input_data *input)
// {
//     if (*token == '\0')
//     {
//         input->_strrno = ft_strnjoin(3, ERR_OPT, token, ERR_USAGE);
//         input->is_error = TRUE;
//     }
//     while (*token && input->is_error == FALSE)
//     {
//         if (*token == 'l') 
//             setflag('l', &input->is_l, input);
//         else if (*token == 'r')
//             setflag('r', &input->is_r, input);
//         else if (*token == 'a')
//             setflag('a', &input->is_a, input);
//         else if (*token == 'R')
//             setflag('R', &input->is_rec, input);
//         else if (*token == 'u')
//             setflag('u', &input->is_u, input);
//         else if (*token == 'g')
//             setflag('g', &input->is_g, input);
//         else if (*token == 'f')
//             setflag('f', &input->is_f, input);
//         else
//             addFlag2(token, input);
//         token++;
//     }
// }

// agregar los path con ':' como separador path1:path2:path3 luego se llama con la funcion 'split_args(':')' 
static int addDir(char *token, t_input_data *input)
{
    //struct stat file_info;
    char        *temp;

    if (!input->_root_paths)
        input->_root_paths = ft_strjoin("", token);
    else
    {
        temp = ft_strnjoin(3, input->_root_paths, ":", token);
        if (!temp)
            return (FALSE);
        free(input->_root_paths);
        input->_root_paths = temp;
    }
    return (TRUE);
}

int parse_input(char **av, t_input_data *input)
{
    int i;
    char *token;

    input->is_error = FALSE;
    i = 1;
    while (av[i] && input->is_error == FALSE)
    {
        token = av[i];
        if (ft_strncmp(token, "--color", 8) == 0)
            input->is_color = TRUE;
        else if (*token == '-')
        {
            if (is_flag(token + 1, input) == TRUE)
                addFlag(token + 1, input);
        }
        else
            addDir(token, input); 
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
// int parse_input(char **av, t_input_data *input)
// {
//     int i;
//     char *token;

//     input->is_error = FALSE;
//     i = 1;
//     while (av[i])
//     {
//         token = av[i];
//         if (*token == '-')
//         {
//             while (*token && *token == '-')
//                 token++;
//             addFlag(token, input);
//         }
//         else
//             addDir(token, input); 
//         i++;
//     }
//     if (input->is_error)
//         return (TRUE);
//     if (input->is_g)
//         input->is_l = TRUE;
//     input->_paths = ft_split_arg(input->_root_paths, ':');
//     return (FALSE);
// }
