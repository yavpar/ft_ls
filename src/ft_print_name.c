#include "data_structure.h"

void print_col_name(t_info *entry, t_input_data *data)
{
    if (data->is_G)
    {
        struct stat st = entry->st;
        if (st.st_mode & S_IXUSR ||
            st.st_mode & S_IXGRP ||
            st.st_mode & S_IXOTH)
            ft_printf(C_BOLD C_RED "%s" C_RESET, entry->name );
        else if (entry->type == 'd' && ft_strncmp(entry->name, ".", 1) != 0 && ft_strncmp(entry->name, "..", 2) != 0)
            ft_printf(C_BOLD C_BLUE "%s" C_RESET, entry->name );
        else if (entry->type == 'l')
            ft_printf(C_MAGENTA "%s" C_RESET, entry->name );
        else
            ft_printf("%s", entry->name);
        return ;
    }
    ft_printf("%s", entry->name);
}