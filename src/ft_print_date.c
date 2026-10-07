#include "ft_ls.h"

void print_col_date(t_info *entry, t_input_data *data)
{
	// if (data->is_u)
	//     entry->date = ft_get_time((time_t)entry->st.st_atime);
	// else
	(void)data;
	entry->date = ft_get_time((time_t)entry->st.st_mtime);
	if (!entry->date)
	{
		data->exit_code = 2;
		data->fatal = 1;
		return ;
	}
	ft_printf("%s ", entry->date);
}
