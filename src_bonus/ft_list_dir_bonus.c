/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_list_dir_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:47 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/19 19:54:17 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

void	print_directories(t_list **dirs, t_input_data *input, int argc)
{
	t_list	*current;
	t_info	*i;

	current = *dirs;
	while (current && !input->fatal)
	{
		i = (t_info *)current->content;
		list_dir(i->path, input, argc);
		current = current->next;
	}
}

int	ft_get_data_entry(char *path, t_info *i, char *name, t_input_data *data)
{
	i->name = ft_strdup(name);
	fill_meta(path, i);
	if (i->perm)
		i->type = i->perm[0];
	if (!data->has_dir && i->type == 'd')
		data->has_dir = TRUE;
	fill_size(i, data);
	if (has_null_field(i))
		return (mem_error(data));
	ft_set_width(i, data);
	data->total += i->st.st_blocks;
	return (0);
}

//reutilizar esta funcion y agregar condicion cuando sea un directorio
// if (S_ISDIR) OK se llama a dir 
DIR	*open_dir(char *path, t_input_data *input)
{
	DIR	*dir;

	dir = NULL;
	dir = opendir(path);
	if (!dir)
	{
		input->exit_code = 2;
		opendir_error(path, errno);
		return (NULL);
	}
	return (dir);
}

int	read_entry(t_info *file_info, char *name, t_input_data *input, char *path)
{
	char	*new_path;

	new_path = ft_join_path(path, name);
	if (!new_path)
		return (0);
	if (lstat(new_path, &file_info->st))
	{
		opendir_error(path, errno);
		free(new_path);
		return (0);
	}
	if (ft_get_data_entry(new_path, file_info, name, input))
	{
		free(new_path);
		return (0);
	}
	free(new_path);
	return (1);
}

// recorre el directorio y guarda una lista con la informacion de cada
// archivo/directorio encontrado
// la lista se crea ya ordenadamente con respecto los flags
int	get_data_dir(t_list **lst_dir, char *path, t_input_data *input)
{
	DIR				*dir;
	struct dirent	*entry;
	t_info			*file_info;
	t_list			*target;

	dir = open_dir(path, input);
	if (!dir)
		return (1);
	input->total = 0;
	input->has_dir = FALSE;
	entry = readdir(dir);
	while (entry)
	{
		if (input->is_a || entry->d_name[0] != '.')
		{
			if (alloc_structs(&file_info, &target) == 0)
				return (closedir(dir), mem_error(input));
			if (read_entry(file_info, entry->d_name, input, path) == 0)
				return (err_in_readdir(file_info, target, lst_dir, dir));
			sort_struct(lst_dir, target, input);
		}
		entry = readdir(dir);
	}
	closedir(dir);
	return (0);
}
