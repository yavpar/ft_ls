#include "ft_ls_bonus.h"

void print_col_owner(t_info *entry, t_input_data *data)
{
    if (data->is_g)
        return ;
    print_width(data->owner_width, entry->owner);
    ft_printf("%s ", entry->owner);
}
