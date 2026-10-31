/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_set_width.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 19:52:05 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/19 19:52:05 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

void	set_dev_maj_min(t_info *f_info, t_input_data *data, int *len)
{
	if (f_info->dev_major)
	{
		*len = (int)ft_strlen(f_info->dev_major);
		if (*len > data->major_width)
			data->major_width = *len;
		*len = (int)ft_strlen(f_info->dev_minor);
		if (*len > data->minor_width)
			data->minor_width = *len;
	}
}

static void	ft_set_width2(t_info *f_info, t_input_data *data, int *len)
{
	if (f_info->group)
	{
		*len = (int)ft_strlen(f_info->group);
		if (*len > data->group_width)
			data->group_width = *len;
	}
	if (f_info->size)
	{
		*len = (int)ft_strlen(f_info->size);
		if (*len > data->size_width)
			data->size_width = *len;
	}
	if (f_info->link_target)
	{
		*len = (int)ft_strlen(f_info->link_target);
		if (*len > data->linkpath_width)
			data->linkpath_width = *len;
	}
	set_dev_maj_min(f_info, data, len);
}

/*
**  ft_set_width — actualiza los anchos maximos de cada columna en 'data'
**  Se llama por cada entrada encontrada en get_data_dir.
**  Compara el strlen del campo actual con el maximo guardado
**  y actualiza si el nuevo es mayor.
*/
void	ft_set_width(t_info *f_info, t_input_data *data)
{
	int	len;

	if (data->is_a == 0 && (f_info->name[0] == '.'))
		return ;
	if (f_info->inode)
	{
		len = (int)ft_strlen(f_info->inode);
		if (len > data->inode_width)
			data->inode_width = len;
	}
	if (f_info->links)
	{
		len = (int)ft_strlen(f_info->links);
		if (len > data->links_width)
			data->links_width = len;
	}
	if (f_info->owner)
	{
		len = (int)ft_strlen(f_info->owner);
		if (len > data->owner_width)
			data->owner_width = len;
	}
	ft_set_width2(f_info, data, &len);
}
