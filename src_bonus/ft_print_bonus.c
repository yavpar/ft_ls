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

static void print_header(char *path, t_input_data *data, int argc)
{
    (void)argc;
    if (path != NULL && (data->dir_count > 1 || data->is_rec))
        ft_printf("%s:\n", path);
    if (path != NULL)
    {
        if (data->is_h)
        {
            char *h = ft_size_human(data->total * 512);
            ft_printf("total %s\n", h);
            free(h);
        }
        else
            ft_printf("total %d\n", data->total / 2);
    }
}

void print_entry(t_list **new_dir, t_input_data *data, char *path, int argc)
{
    int i;
    t_list *current;
    t_info *info;
    funct colunms[] = {print_col_inode, print_col_perm, print_col_link,\
        print_col_owner, print_col_group, print_col_size, print_col_date,\
        print_col_name, NULL };

    if (data->is_l)
        print_header(path, data, argc);
    else if (path != NULL && (data->dir_count > 1 || data->is_rec))
        ft_printf("%s:\n", path);
    data->print_count++;
    current = *new_dir;
    while (current)
    {
        info = (t_info *)current->content;
        i = 0;
        while (colunms[i])
        {
            if (data->is_l || colunms[i] == print_col_inode
                || colunms[i] == print_col_name)
            {
                //ft_printf("imprimiendo[%d]...\n", i);
                colunms[i](info, data);
            }
            i++;
        }
        current = current->next;
    }
}

void print_width(int width_max, char *str)
{
    int width = width_max;
    int space = width - ft_strlen(str);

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
