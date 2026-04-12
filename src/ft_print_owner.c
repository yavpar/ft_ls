#include "data_structure.h"

void ft_print_col_owner(t_info *entry, t_input_data *data)
{
    if (data->is_l)
    {
        print_width(data->owner_width,entry->owner);
        ft_printf("%s  ", entry->owner);
    }
}