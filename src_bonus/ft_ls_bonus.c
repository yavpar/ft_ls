/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ls_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:47 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:50 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

void ls_recursion(t_list **oldNode, t_input_data *input, int argc)
{
    t_list  *current;
    t_info  *file_info;

    current = *oldNode;
    while (current && !input->fatal)
    {
        file_info = (t_info *)current->content;
        if (file_info->type == 'd'
            && ft_strncmp(file_info->name, ".", 2) != 0
            && ft_strncmp(file_info->name, "..", 3) != 0)
            list_dir(file_info->path, input, argc);
        current = current->next;
    }
}

int list_dir(char *path, t_input_data *input, int argc)
{
    t_list *new_dir = NULL;

    // input->total = 0;
    reset_width(input);
    if (get_data_dir(&new_dir, path, input))
        return (1);
    compose_dev_size(&new_dir, input);
    if (input->print_count != 0)
        ft_printf("\n");
    print_entry(&new_dir, input, path, argc);
    reset_width(input);
    if (input->is_rec && new_dir && input->has_dir)
        ls_recursion(&new_dir, input, argc);
    clear_list(&new_dir);
    return (0);
}

// aloca memoria para la estrucura y un nodo de la lista
// si hay error del kernel libera y sale
int alloc_structs(t_info **file_info, t_list **target)
{
    *file_info = ft_calloc(1, sizeof(t_info));
    if (!*file_info)
        return (0);
    *target = ft_lstnew(*file_info);
    if (!*target)
    {
        free(*file_info);
        return (0);
    }
    return (1);
}

// recorre la lista de argumentos 
// detecta si es un file o directory
// si es un file recupera la info y guarda el resultado en files
// si es un directory guarda la info en dirs
// las listas ya estan ordenadas con respecto a los flags 
int sort_arguments(char *argument, t_list **files, t_list **dirs, t_input_data *input)
{
    t_list *target;
    t_info *info;

    if (mystat(argument, input) == 0)
        return (1);
    if (alloc_structs(&info, &target) == 0)
    {
        ft_putstr_fd(PROG_NAME ": memory exhausted\n", STDERR_FILENO);
        input->exit_code = 2;
        input->fatal = 1;
        return (2);
    }
    info->st = input->st;
    if (ft_get_data_entry(argument, info, argument, input))
    {
        clear_entry(info);
        free(target);
        return (2);
    }
    if (S_ISDIR(info->st.st_mode))// verificar flag -d ?
        sort_struct(dirs, target, input);
    else
        sort_struct(files, target, input);
    return (0);
}

void ft_ls(t_input_data *input, int argc)
{
    t_list *files = NULL;
    t_list *dirs = NULL;
    int i;

    if (!input->_paths)
    {
        input->print_count = 0;
        list_dir(".", input, argc);
        return ;
    }
    i = 0;
    while (input->_paths[i] && !input->fatal)
    {
        sort_arguments(input->_paths[i], &files, &dirs, input);
        i++;
    }
    if (input->fatal)
    {
        alloc_free(&dirs, &files, NULL);
        return ;
    }
    print_lists(files, dirs, input, argc);
    //alloc_free(&dirs, &files, input);
}
