#include "data_structure.h"

void print_col_date(t_info *entry, t_input_data *data)
{
    if (entry->name[0] == '.')
    {
        if (data->is_l && data->is_a)
            ft_printf("%s  ", entry->mTime);
    }
    else
        ft_printf("%s  ", entry->mTime);
}