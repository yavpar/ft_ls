/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_ls_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:48 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:53 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

int mystat(char *path, t_input_data *input)
{
    if (lstat(path, &input->st) != 0)
    {
        access_error(path, errno);
        input->exit_code = 2;
        return (0);
    }
    return (1);
}

void print_lists(t_list *files, t_list *dirs, t_input_data *input, int argc)
{
    // para bono si flag -d se imprimen primero los dirs y despues files
    // if (input->is_d)
    // {
    //     print_directory(&dirs, &files, input);
    //     return ;
    // }
    input->dir_count = ft_lstsize(dirs);
    if (files)
    {
        input->dir_count++;
        print_entry(&files, input, NULL, 0);
        clear_list(&files);
    }
    if (dirs)
    {
        print_directories(&dirs, input, argc);
        clear_list(&dirs);
    }
}

// ordena 'data' en 'dir' con respecto a los flags en input
int sort_struct(t_list **dir, t_list *data, t_input_data *input)
{
    int pos;
    int (*cmp)(void *, void *);

    pos = 0;
    if (input->is_t && input->is_u && input->is_r)              /* [-ur] [-tur] */
        cmp = cmp_atime_asc;
    else if (input->is_t && input->is_u)                        /* [-u]  [-tu]  */
        cmp = cmp_atime_desc;
    else if (input->is_t && input->is_r)         /* [-tr] */
        cmp = cmp_mtime_asc;
    else if (input->is_t)                        /* [-t]  */
        cmp = cmp_mtime_desc;
    else if (input->is_r)                        /* [-r]  */
        cmp = cmp_name_desc;
    else
        cmp = cmp_name_asc;
    pos = ft_lst_find_if(dir, data, cmp);
    ft_lst_insert(dir, data, pos);
    return (TRUE);
}
// int sort_struct(t_list **dir, t_list *data, t_input_data *input)
// {
//     int pos;
//     int (*cmp)(void *, void *);

//     pos = 0;

//     if (input->is_t && input->is_r) // [-tr]
//         cmp = cmp_mtime_asc;
//     else if (input->is_t) // [-t]
//         cmp = cmp_mtime_desc;
//     else if (input->is_r) // [-r]
//         cmp = cmp_name_desc;
//     else
//         cmp = cmp_name_asc;

//     pos = ft_lst_find_if(dir, data, cmp);
//     ft_lst_insert(dir, data, pos);
//     return TRUE;
// }

static void ft_set_width2(t_info *f_info, t_input_data *data)
{
    int len;

    if (f_info->group)
    {
        len = (int)ft_strlen(f_info->group);
        if (len > data->group_width)
            data->group_width = len;
    }
    {
        len = (int)ft_strlen(f_info->size);
        if (len > data->size_width)
            data->size_width = len;
    }
    if (f_info->link_target)
    {
        len = (int)ft_strlen(f_info->link_target);
        if (len > data->linkpath_width)
            data->linkpath_width = len;
    }
    if (f_info->dev_major)
    {
        len = (int)ft_strlen(f_info->dev_major);
        if (len > data->major_width)
            data->major_width = len;
        len = (int)ft_strlen(f_info->dev_minor);
        if (len > data->minor_width)
            data->minor_width = len;
    }
}


/*
**  ft_set_width — actualiza los anchos maximos de cada columna en 'data'
**  Se llama por cada entrada encontrada en get_data_dir.
**  Compara el strlen del campo actual con el maximo guardado
**  y actualiza si el nuevo es mayor.
*/
void ft_set_width(t_info *f_info, t_input_data *data)
{
    int len;
    if (data->is_a == 0 && (f_info->name[0] == '.'))
        return;
    if (f_info->inode)
    {
        len = (int)ft_strlen(f_info->inode);
        if (len > data->inode_width)
            data->inode_width = len;
    }
    if (f_info->links)
    {
        len = (int)ft_strlen(f_info->links);
        if (len > data->links_width)
            data->links_width = len;
    }
    if (f_info->owner)
    {
        len = (int)ft_strlen(f_info->owner);
        if (len > data->owner_width)
            data->owner_width = len;
    }
    ft_set_width2(f_info, data);
}
