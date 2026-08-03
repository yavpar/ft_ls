#include "data_structure.h"

void print_col_group(t_info *entry, t_input_data *data)
{
    if (data->is_g || data->is_G)
        return ;
    if (entry->name[0] == '.')
    {
        if (data->is_l && data->is_a)
        {
            print_width(data->group_width, entry->group);
            ft_printf("%s ", entry->group);
        }
    }
    else
    {
        print_width(data->group_width, entry->group);
        ft_printf("%s ", entry->group);
    }
}