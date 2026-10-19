/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_list_dir_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:21:47 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:21:50 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls_bonus.h"

static char	*build_dev_str(t_info *i, t_input_data *d)
{
	char	buf[64];
	int		pad;

	buf[0] = '\0';
	pad = d->major_width - (int)ft_strlen(i->dev_major);
	while (pad-- > 0)
		ft_strlcat(buf, " ", sizeof(buf));
	ft_strlcat(buf, i->dev_major, sizeof(buf));
	ft_strlcat(buf, ", ", sizeof(buf));
	pad = d->minor_width - (int)ft_strlen(i->dev_minor);
	while (pad-- > 0)
		ft_strlcat(buf, " ", sizeof(buf));
	ft_strlcat(buf, i->dev_minor, sizeof(buf));
	return (ft_strdup(buf));
}

/*
**  compose_dev_size — segunda pasada sobre la lista.
**  El "major, minor" solo se puede componer cuando ya se conocen
**  los anchos de todo el directorio, asi que se hace aqui y no
**  en ft_get_data_entry. Luego recalcula size_width incluyendolos.
*/
void compose_dev_size(t_list **lst, t_input_data *data)
{
	t_list *cur;
	t_info *i;
	// char   *pad;
	int     len;

	cur = *lst;
	while (cur)
	{
		i = (t_info *)cur->content;
		if (i->dev_major)
		{
			free(i->size);
			i->size = build_dev_str(i, data);
		}
		len = (int)ft_strlen(i->size);
		if (len > data->size_width)
			data->size_width = len;
		cur = cur->next;
	}
}

void print_directories(t_list **dirs, t_input_data *input, int argc)
{
	t_list *current;
	t_info *i;

	current = *dirs;
	while (current && !input->fatal)
	{
		i = (t_info *)current->content;
		list_dir(i->path, input, argc);
		current = current->next;
	}
}

/*
**  has_null_field — TRUE si alguna asignacion de ft_get_data_entry fallo.
**  link_target queda fuera: es NULL legitimamente si no es un symlink.
*/
static int has_null_field(t_info *f)
{
	return (!f->path || !f->name || !f->inode || !f->links
		|| !f->perm || !f->owner || !f->group || !f->size);
}

int ft_get_data_entry(char *path, t_info *f_info, char *name, t_input_data *data)
{
	f_info->path  = ft_strdup(path);
	f_info->name  = ft_strdup(name);
	// f_info->inode = ft_ulltoa((unsigned long long)f_info->st.st_ino);
	if (f_info->st.st_ino == 0)
		f_info->inode = ft_strdup("?");
	else
		{f_info->inode = ft_ulltoa((unsigned long long)f_info->st.st_ino);}
	f_info->mtime = f_info->st.st_mtime;
	f_info->atime = f_info->st.st_atime;
	f_info->links = ft_itoa((int)f_info->st.st_nlink);
	f_info->perm  = ft_get_perm(f_info->st.st_mode);
	if (f_info->perm)
		f_info->type = f_info->perm[0];
	if (!data->has_dir && f_info->type == 'd')
		data->has_dir = TRUE;
	f_info->has_xattr = ft_has_xattr(path);
	f_info->has_acl = ft_has_acl(path);
	f_info->has_selinux = ft_has_selinux(path);
	f_info->owner = ft_get_owner(f_info->st.st_uid);
	f_info->group = ft_get_group(f_info->st.st_gid);
	f_info->link_target = ft_get_link(path);
	if (S_ISBLK(f_info->st.st_mode) || S_ISCHR(f_info->st.st_mode))
	{
		f_info->dev_major = ft_itoa((int)major(f_info->st.st_rdev));
		f_info->dev_minor = ft_itoa((int)minor(f_info->st.st_rdev));
		f_info->size = ft_strdup("");
	}
	else if (data->is_h)
		f_info->size = ft_size_human(f_info->st.st_size);
	else
		f_info->size = ft_itoa((int)f_info->st.st_size);
	if (has_null_field(f_info))
	{
		ft_putstr_fd(PROG_NAME ": memory exhausted\n", STDERR_FILENO);
		data->exit_code = 2;
		data->fatal = 1;
		return (1);
	}
	ft_set_width(f_info, data);
	data->total += f_info->st.st_blocks;
	return (0);
}

//reutilizar esta funcion y agregar condicion cuando sea un directorio
// if (S_ISDIR) OK se llama a dir 
DIR *open_dir(char *path, t_input_data *input)
{
	DIR *dir = NULL;

	// input->total = input->st.st_blocks;
	dir = opendir(path);
	if (!dir)
	{
		input->exit_code = 2;
		opendir_error(path, errno);
		return (NULL);
	}
	return(dir);
}

int read_entry(t_info *file_info, char *name, t_input_data *input, char *path)
{
	char *new_path;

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

// recorre el directorio y guarda una lista con la informacion de cada archivo/directorio encontrado
// la lista se crea ya ordenadamente con respecto los flags
int get_data_dir(t_list **lst_dir, char *path, t_input_data *input)
{
	DIR *dir;
	struct dirent *entry;
	t_info *file_info;
	t_list *target;

	dir = open_dir(path, input);
	if (!dir)
		return (1);
	input->total = 0;
	input->has_dir = FALSE;
	while ((entry = readdir(dir)) != NULL)
	{
		if (!input->is_a && entry->d_name[0] == '.')
			continue ;
		if (alloc_structs(&file_info, &target) == 0)
		{
			ft_putstr_fd(PROG_NAME ": memory exhausted\n", STDERR_FILENO);
			input->exit_code = 2;
			input->fatal = 1;
			closedir(dir);
			return (1);
		}
		if (read_entry(file_info, entry->d_name, input, path) == 0)
		   return (err_in_readdir(file_info, target, lst_dir, dir));
		sort_struct(lst_dir, target, input);
	}
	closedir(dir);
	return (0);
}
