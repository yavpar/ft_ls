#include "data_structure.h"

void print_col_owner(t_info *entry, t_input_data *data)
{
    if (entry->name[0] == '.')
    {
        if (data->is_l && data->is_a)
        {
            print_width(data->owner_width,entry->owner);
            ft_printf("%s  ", entry->owner);
        }
    }
    else 
    {
        print_width(data->owner_width,entry->owner);
        ft_printf("%s  ", entry->owner);
    }
}