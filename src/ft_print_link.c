#include "data_structure.h"

void print_col_link(t_info *entry, t_input_data *data)
{
    if (data->is_l)
    {
        print_width(data->links_width, entry->links);
        ft_printf("%s ", entry->links);
    }
}