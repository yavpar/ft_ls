/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:42 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:16 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

static void print_header(char *path, t_input_data *data, int argc)
{
    (void)argc;
    if (path != NULL && (data->dir_count > 1 || data->is_R))
        ft_printf("%s:\n", path);
    if (path != NULL)
        ft_printf("total %d\n", data->total / 2);
}

/*
**  print_one — imprime una entrada recorriendo el array de columnas.
**  Sin -l solo salen inodo y nombre; el resto de columnas pertenecen
**  al formato largo.
*/
static void	print_one(t_info *info, t_input_data *data, funct *cols)
{
	int	i;

	i = 0;
	while (cols[i])
	{
		if (data->is_l || cols[i] == print_col_inode
			|| cols[i] == print_col_name)
			cols[i](info, data);
		i++;
	}
}

void	print_entry(t_list **new_dir, t_input_data *data, char *path, int argc)
{
	t_list	*current;
	funct	cols[8];

	cols[0] = print_col_perm;
	cols[1] = print_col_link;
	cols[2] = print_col_owner;
	cols[3] = print_col_group;
	cols[4] = print_col_size;
	cols[5] = print_col_date;
	cols[6] = print_col_name;
	cols[7] = NULL;
	if (data->is_l)
		print_header(path, data, argc);
	else if (path != NULL && (data->dir_count > 1 || data->is_R))
		ft_printf("%s:\n", path);
	data->print_count++;
	current = *new_dir;
	while (current)
	{
		print_one((t_info *)current->content, data, cols);
		current = current->next;
	}
}

// void print_entry(t_list **new_dir, t_input_data *data, char *path, int argc)
// {
//     int i;
//     t_list *current;
//     t_info *info;
//     funct colunms[] = {print_col_inode, print_col_perm, print_col_link,
//         print_col_owner, print_col_group, print_col_size, print_col_date,
//         print_col_name, NULL };

//     if (data->is_l)
//         print_header(path, data, argc);
//     else if (path != NULL && (data->dir_count > 1 || data->is_R))
//         ft_printf("%s:\n", path);
//     data->print_count++;
//     current = *new_dir;
//     while (current)
//     {
//         info = (t_info *)current->content;
//         i = 0;
//         while (colunms[i])
//         {
//             if (data->is_l || colunms[i] == print_col_inode
//                 || colunms[i] == print_col_name)
//                 colunms[i](info, data);
//             i++;
//         }
//         current = current->next;
//     }
// }

void print_width(int width_max, char *str)
{
    int width;
    int space;

    width = width_max;
    space = width - ft_strlen(str);
    if (space < 1)
        space = 0;
    while (space)
    {
        ft_printf(" ");
        --space;
    }
}

void print_directory(t_list **dirs, t_list **files, t_input_data *input)
{
    if (dirs && *dirs)
    {
        print_entry(dirs, input, NULL, 0);
        ft_lstclear(dirs, free);
    }
    if (files && *dirs)
    {
        print_entry(files, input, NULL, 0); 
        ft_lstclear(files, free);
    }
}
/*
ahora que tenemos el makefile separando cada programa, necesito ahora modificar los parse de cada uno, ya que el mandatory solo gestiona los flags -larRt. 
entonces para comenzar necesito que el parse haga:
aceptar unicamente esos flags, sino sale del programa con el mensaje adecuado y el valor de retorno que el ls lanza en fedora. 
como ls sin el flag -l es un bono, voy a imponer que si en los flags no esta -l lanzo igual un mensaje de error a la excepcion de que no halla ningun flag entonces imprime cada nombre del directorio en una sola columna, cosa que ya el programa lo hace. 
dime que modificaciones se deben realizar? sin modificar el archivo al menos que yo te lo diga.
revisa el main y el parse
*/
