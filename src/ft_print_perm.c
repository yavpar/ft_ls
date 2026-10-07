#include "ft_ls.h"

void print_col_perm(t_info *entry, t_input_data *data)
{
    (void)data;
    ft_printf("%s ", entry->perm);
}
