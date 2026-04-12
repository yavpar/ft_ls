#include "data_structure.h"

void print_col_size(t_info *entry, t_input_data *data)
{
    if (data->is_l)
    {
        print_width(data->size_width, entry->size);
        ft_printf("%s  ", entry->size);
    }
}