/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_size.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:42 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:20 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

void print_col_size(t_info *entry, t_input_data *data)
{
    print_width(data->size_width, entry->size);
    ft_printf("%s ", entry->size);
}
