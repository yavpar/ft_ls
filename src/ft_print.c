#include "data_structure.h"

// preguntar a claude como introducir esta funcion limpiamente en 'get_data_dir()'
void print_entry(t_info *info, t_input_data *data)
{
    funct colunms[] = {
        print_col_inode,
        print_col_perm,
        print_col_link,
        //print_col_owner,
        print_col_group,
        print_col_size,
        print_col_date,
        print_col_name,
        NULL
    };

    int i = 0;
    while (colunms[i])
    {
        colunms[i](info, data);
        i++;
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