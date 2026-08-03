#include "data_structure.h"

void print_col_inode(t_info *entry, t_input_data *data)
{
    if (entry->name[0] == '.')
    {
        if (data->is_l && data->is_a && data->is_i)
        {
            print_width(data->inode_width, entry->inode);
            ft_printf("%s ", entry->inode);
        }
    }
    else if (data->is_l && data->is_i)
    {
        print_width(data->inode_width, entry->inode);
        ft_printf("%s ", entry->inode);
    }
}