#include "data_structure.h"

void print_col_link(t_info *entry, t_input_data *data)
{
    if (entry->name[0] == '.')
    {
        if (data->is_l && data->is_a && entry->links)
        {
            print_width(data->links_width, entry->links);
            ft_printf("%s ", entry->links);
        }
    }
    else
    {
        if (data->is_l && entry->links)
        {
            print_width(data->links_width, entry->links);
            ft_printf("%s ", entry->links);
        }
    }
}