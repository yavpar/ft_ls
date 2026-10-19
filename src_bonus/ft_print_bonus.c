/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:47 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:50 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

/*
**  print_header — cabecera "path:" y linea "total".
**  Con -h el total va en formato humano: st_blocks cuenta bloques de
**  512 bytes, de ahi el *512 para pasarlo a bytes antes de formatear.
*/
static void	print_header(char *path, t_input_data *data, int argc)
{
	char	*h;

	(void)argc;
	if (path != NULL && (data->dir_count > 1 || data->is_rec))
		ft_printf("%s:\n", path);
	if (path == NULL)
		return ;
	if (data->is_h)
	{
		h = ft_size_human(data->total * 512);
		ft_printf("total %s\n", h);
		free(h);
	}
	else
		ft_printf("total %d\n", data->total / 2);
}

/*
**  print_one — imprime una entrada recorriendo el array de columnas.
**  Sin -l solo salen inodo y nombre; el resto de columnas pertenecen
**  al formato largo.
*/
static void	print_one(t_info *info, t_input_data *data, t_funct *cols)
{
	int	i;

	i = 0;
	while (cols[i])
	{
		if (data->is_l || cols[i] == print_col_inode\
            || cols[i] == print_col_name)
			cols[i](info, data);
		i++;
	}
}

void	print_entry(t_list **new_dir, t_input_data *data, char *path, int argc)
{
	t_list	*current;
	t_funct	cols[9];

	cols[0] = print_col_inode;
	cols[1] = print_col_perm;
	cols[2] = print_col_link;
	cols[3] = print_col_owner;
	cols[4] = print_col_group;
	cols[5] = print_col_size;
	cols[6] = print_col_date;
	cols[7] = print_col_name;
	cols[8] = NULL;
	if (data->is_l)
		print_header(path, data, argc);
	else if (path != NULL && (data->dir_count > 1 || data->is_rec))
		ft_printf("%s:\n", path);
	data->print_count++;
	current = *new_dir;
	while (current)
	{
		print_one((t_info *)current->content, data, cols);
		current = current->next;
	}
}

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
