/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_name_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:48 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:52 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

/*
**  -G (BONUS): vista en colores, como el ls de BSD.
**  El orden de las ramas importa: un directorio tiene el bit 'x',
**  asi que hay que comprobar el tipo ANTES que los permisos.
*/
static void print_name_color(t_info *entry)
{
    if (entry->type == 'd')
        ft_printf(C_BOLD C_BLUE "%s" C_RESET, entry->name);
    else if (entry->type == 'l')
        ft_printf(C_MAGENTA "%s" C_RESET, entry->name);
    else if (entry->st.st_mode & (S_IXUSR | S_IXGRP | S_IXOTH))
        ft_printf(C_GREEN "%s" C_RESET, entry->name);
    else
        ft_printf("%s", entry->name);
}

void print_col_name(t_info *entry, t_input_data *data)
{
    if (data->is_color)
        print_name_color(entry);
    else
        ft_printf("%s", entry->name);
    if (data->is_l && entry->link_target)
        ft_printf(" -> %s", entry->link_target);
    ft_printf("\n");
}
// void print_col_name(t_info *entry, t_input_data *data)
// {
//     if (data->is_G)
//         print_name_color(entry);
//     else
//         ft_printf("%s", entry->name);
//     if (data->is_l && entry->link_target)
//         ft_printf(" -> %s", entry->link_target);
//     ft_printf("\n");
// }
