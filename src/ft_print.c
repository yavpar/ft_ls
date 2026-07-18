#include "data_structure.h"

// preguntar a claude como introducir esta funcion limpiamente en 'get_data_dir()'
void print_entry(t_list **new_dir, t_input_data *data)
{
    funct colunms[] = {
        print_col_inode,
        print_col_perm,
        print_col_link,
        print_col_owner,
        print_col_group,
        print_col_size,
        print_col_date,
        print_col_name,
        NULL
    };
    int i;
    t_list *current;
    t_info *info;
    
    current = *new_dir;
    while (current)
    {
        info = (t_info *)current->content;
        i = 0;
        while (colunms[i])
        {
            colunms[i](info, data);
            i++;
        }
        current = current->next;
    }
}

void print_width(int width_max, char *str)
{
    int width = width_max;
    int space = width - ft_strlen(str);

    while (space)
    {
        ft_printf(" ");
        --space;
    }
}