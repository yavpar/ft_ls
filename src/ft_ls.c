#include "data_structure.h"

void ls_recursion(t_list **oldNode, t_input_data *input, int argc)
{
    t_list  *current;
    t_info  *file_info;

    current = *oldNode;
    while (current)
    {
        file_info = (t_info *)current->content;
        if (file_info->type == 'd'
            && ft_strncmp(file_info->name, ".", 2) != 0
            && ft_strncmp(file_info->name, "..", 3) != 0)
        {
            ft_printf("\n");
            list_dir(file_info->path, input, argc);
        }
            current = current->next;
    }
}

int ft_has_dir(t_list **dir)
{
    t_list *current;
    t_info *target;

    current = *dir;
    while (current)
    {
        target = (t_info *)current->content;
        if (target->type == 'd'
            && ft_strncmp(target->name, ".", 2) != 0
            && ft_strncmp(target->name, "..", 3) != 0)
            return (TRUE);
        current = current->next;
    }
    return (FALSE);
}

int list_dir(char *path, t_input_data *input, int argc)
{
    t_list *new_dir = NULL;
    input->total = 0;
    reset_width(input);
    get_data_dir(&new_dir, path, input);
    print_entry(&new_dir, input, path, argc);
    reset_width(input);
    if (input->is_R && new_dir && ft_has_dir(&new_dir))
        ls_recursion(&new_dir, input, argc);
    clear_list(&new_dir);
    ft_lstclear(&new_dir, free);
    return (0);
}

int mystat(char *path, t_input_data *input)
{
    if (lstat(path, &input->st) != 0)
    {
        opendir_error(path, errno);
        return (0);
    }
    return (1);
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
        return (2);
    info->st = input->st;
    ft_get_data_entry(argument, info, argument, input);
    if (S_ISDIR(info->st.st_mode))// verificar flag -d ?
        sort_struct(dirs, target, input);
    else
        sort_struct(files, target, input);
    return (0);
}

void print_directories(t_list **dirs, t_input_data *input, int argc)
{
    t_list *current;
    t_info *i;

    current = *dirs;
    while (current)
    {
        i = (t_info *)current->content;
        list_dir(i->path, input, argc);
        current = current->next;
    }
}

void print_lists(t_list *files, t_list *dirs, t_input_data *input, int argc )
{
    // para bono si flag -d se imprimen primero los dirs y despues files
    // if (input->is_d)
    // {
    //     print_directory(&dirs, &files, input);
    //     return ;
    // }
    if (files)
    {
        print_entry(&files, input, NULL, 0);
        ft_lstclear(&files, free);
    }
    if (dirs)
    {
        print_directories(&dirs, input, argc);
        ft_lstclear(&dirs, free);
    }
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
    while (input->_paths[i])
    {
        if (sort_arguments(input->_paths[i], &files, &dirs, input))
            return ; 
        i++;
    }
    print_lists(files, dirs, input, argc);
    alloc_free(&dirs, &files, input);
}
