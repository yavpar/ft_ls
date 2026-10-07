#include "ft_ls_bonus.h"

void print_col_group(t_info *entry, t_input_data *data)
{
    if (data->is_G)
        return ;
    ft_printf("%s", entry->group);
    print_width(data->group_width, entry->group);
    ft_printf(" ");
}
// void print_col_group(t_info *entry, t_input_data *data)
// {
//     print_width(data->group_width, entry->group);
//     ft_printf("%s ", entry->group);
// }
