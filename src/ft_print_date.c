#include "data_structure.h"

void print_col_date(t_info *entry, t_input_data *data)
{
    if (data->is_u)//BONUS
        entry->date = ft_get_time((time_t)entry->st.st_atime);
    else
        entry->date = ft_get_time((time_t)entry->st.st_mtime);

    if (entry->name[0] == '.')
    {
        if (data->is_l && data->is_a)
            ft_printf("%s ", entry->date);
    }
    else
        ft_printf("%s ", entry->date);
}