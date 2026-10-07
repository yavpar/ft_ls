#include "ft_ls.h"

void print_col_group(t_info *entry, t_input_data *data)
{
    ft_printf("%s", entry->group);
    print_width(data->group_width, entry->group);
    ft_printf(" ", entry->group);
}
