#include "data_structure.h"

void print_col_inode(t_info *entry, t_input_data *data)
{
    if (data->is_i)
    {
        print_width(data->inode_width, entry->inode);
        ft_printf("%s ", entry->inode);
    }
}