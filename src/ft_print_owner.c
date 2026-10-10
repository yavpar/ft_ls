#include "ft_ls.h"

void print_col_owner(t_info *entry, t_input_data *data)
{
    ft_printf("%s", entry->owner);
    print_width(data->owner_width, entry->owner);
    ft_printf(" ");
}
