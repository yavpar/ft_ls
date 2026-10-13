#include "ft_ls_bonus.h"

void print_col_link(t_info *entry, t_input_data *data)
{
    (void)data;
    print_width(data->links_width, entry->links);
    ft_printf("%s ", entry->links);
}
