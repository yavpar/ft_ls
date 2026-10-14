/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_inode_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:48 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:51 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

void print_col_inode(t_info *entry, t_input_data *data)
{
    if (!data->is_i)
        return ;
    print_width(data->inode_width, entry->inode);
    ft_printf("%s ", entry->inode);
}
