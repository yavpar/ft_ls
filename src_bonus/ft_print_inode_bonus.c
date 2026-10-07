#include "ft_ls_bonus.h"

void print_col_inode(t_info *entry, t_input_data *data)
{
    if (!data->is_i)
        return ;
    print_width(data->inode_width, entry->inode);
    ft_printf("%s ", entry->inode);
}
