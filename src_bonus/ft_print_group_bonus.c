/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_group_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:47 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:51 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

void print_col_group(t_info *entry, t_input_data *data)
{
    if (data->is_G)
        return ;
    ft_printf("%s", entry->group);
    print_width(data->group_width, entry->group);
    ft_printf(" ");
}
