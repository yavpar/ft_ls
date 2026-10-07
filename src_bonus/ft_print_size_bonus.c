#include "ft_ls_bonus.h"

void print_col_size(t_info *entry, t_input_data *data)
{
    print_width(data->size_width, entry->size);
    ft_printf("%s ", entry->size);
}
