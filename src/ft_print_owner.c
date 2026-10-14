/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_owner.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:42 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:19 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

void print_col_owner(t_info *entry, t_input_data *data)
{
    ft_printf("%s", entry->owner);
    print_width(data->owner_width, entry->owner);
    ft_printf(" ");
}
