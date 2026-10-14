/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_date.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:42 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:17 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
