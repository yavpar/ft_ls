#include "data_structure.h"

void print_col_perm(t_info *entry, t_input_data *data)
{
    (void)data;
    ft_printf("%s",entry->perm);
    if (entry->has_xattr)
        ft_printf("@ ");
    else if (entry->has_acl)
        ft_printf("+ ");
    else
        ft_printf("  ");
}
