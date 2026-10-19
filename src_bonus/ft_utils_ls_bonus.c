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
    if (input->is_t && input->is_u && input->is_r)
        cmp = cmp_atime_asc;
    else if (input->is_t && input->is_u)
        cmp = cmp_atime_desc;
    else if (input->is_t && input->is_r)
        cmp = cmp_mtime_asc;
    else if (input->is_t)
        cmp = cmp_mtime_desc;
    else if (input->is_r)
        cmp = cmp_name_desc;
    else
        cmp = cmp_name_asc;
    pos = ft_lst_find_if(dir, data, cmp);
    ft_lst_insert(dir, data, pos);
    return (TRUE);
}


