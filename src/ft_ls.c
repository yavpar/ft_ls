#include "data_structure.h"

int list_dir(char *path, t_input_data *input, int argc);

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
    if (get_data_dir(&new_dir, path, input) == 0)
        print_entry(&new_dir, input, path, argc);
    if (input->is_R && new_dir && ft_has_dir(&new_dir))
        ls_recursion(&new_dir, input, argc);
    ft_lstclear(&new_dir, free);
    return (0);
}

void ft_ls(t_input_data *input, int argc)
{
    int i;
    char **path;

    i = 0;
    path = input->_paths;
    if (!input->_paths)
    {
        input->print_count = 0;
        list_dir(".", input, argc);
    }
    else
    {
        while (path[i])
        {
            input->print_count = i;
            list_dir(path[i], input, argc);
            i++;
        }
    }
}
