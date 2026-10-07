#include "ft_ls_bonus.h"

void print_col_date(t_info *entry, t_input_data *data)
{
    if (data->is_u)
        entry->date = ft_get_time((time_t)entry->st.st_atime);
    else
        entry->date = ft_get_time((time_t)entry->st.st_mtime);
    ft_printf("%s ", entry->date);
}
