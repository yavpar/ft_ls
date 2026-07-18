#include "data_structure.h"

void print_col_size(t_info *entry, t_input_data *data)
{
    if (entry->name[0] == '.')
    {
        if (data->is_l && data->is_a)
        {
            print_width(data->size_width, entry->size);
            ft_printf("%s  ", entry->size);
        }
    }
    else
    {
        print_width(data->size_width, entry->size);
        ft_printf("%s  ", entry->size);
    }
}