/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_clean_data_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:47 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:48 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

void    free_data(t_input_data *input)
{
	if (input->_root_paths)
	{
		free(input->_root_paths);
		input->_root_paths = NULL;
	}
	if (input->_paths)
		freetab((void**)input->_paths, -1);
}

/*
**  clear_entry — libera los campos de un t_info y la struct misma.
**  Usar cuando el nodo todavia no esta en ninguna lista.
*/
void    clear_entry(t_info *i)
{
	if (!i)
		return ;
	ft_freenstr(4, i->path, i->inode, i->perm, i->size);
	ft_freenstr(3, i->links, i->owner, i->group);
	ft_freenstr(3, i->name, i->link_target, i->date);
	ft_freenstr(2, i->dev_major, i->dev_minor);
	free(i);
	i = NULL;
}

void    clear_list(t_list **list)
{
	t_info	*i;
	t_list	*current;

	current = *list;
	i = NULL;
	if (list == NULL || *list == NULL)
		return ;
	while (current)
	{
		i = (t_info *)current->content;
		ft_freenstr(4, i->path, i->inode, i->perm, i->size);
		ft_freenstr(3, i->links, i->owner, i->group);
		ft_freenstr(3, i->name, i->link_target, i->date);
		ft_freenstr(2, i->dev_major, i->dev_minor);
		current = current->next;
	}
	ft_lstclear(list, free);
}

void    alloc_free(t_list **dir, t_list **files, t_input_data *input)
{
	if (dir != NULL && *dir != NULL)
		clear_list(dir);
	if (files != NULL && *files != NULL)
		clear_list(files);
	if (input != NULL)
		free_data(input);
}
