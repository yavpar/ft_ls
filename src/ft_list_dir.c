/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_list_dir.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 19:18:42 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/14 19:20:14 by yparthen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"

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

/*
**  fill_size — para dispositivos de bloque/caracter ls no muestra el
**  tamaño sino "major, minor"; el campo size se compone despues, en
**  compose_dev_size, cuando ya se conocen los anchos del directorio.
*/
static void	fill_size(t_info *i)
{
	if (S_ISBLK(i->st.st_mode) || S_ISCHR(i->st.st_mode))
	{
		i->dev_major = ft_itoa((int)major(i->st.st_rdev));
		i->dev_minor = ft_itoa((int)minor(i->st.st_rdev));
		i->size = ft_strdup("");
	}
	else
		i->size = ft_itoa((int)i->st.st_size);
}

/*
**  mem_error — marca el fallo de memoria y lo propaga.
**  fatal corta los bucles de recorrido; exit_code llega hasta main.
*/
int	mem_error(t_input_data *data)
{
	ft_putstr_fd(PROG_NAME ": memory exhausted\n", STDERR_FILENO);
	data->exit_code = 2;
	data->fatal = 1;
	return (1);
}

static void	fill_meta(char *path, t_info *i)
{
	i->path = ft_strdup(path);
	i->inode = ft_ulltoa((unsigned long long)i->st.st_ino);
	i->mTime = i->st.st_mtime;
	i->aTime = i->st.st_atime;
	i->links = ft_itoa((int)i->st.st_nlink);
	i->perm = ft_get_perm(i->st.st_mode);
	i->has_xattr = ft_has_xattr(path);
	i->owner = ft_get_owner(i->st.st_uid);
	i->group = ft_get_group(i->st.st_gid);
	i->link_target = ft_get_link(path);
}

int	ft_get_data_entry(char *path, t_info *i, char *name, t_input_data *data)
{
	i->name = ft_strdup(name);
	fill_meta(path, i);
	if (i->perm)
		i->type = i->perm[0];
	if (!data->has_dir && i->type == 'd')
		data->has_dir = TRUE;
	fill_size(i);
	if (has_null_field(i))
		return (mem_error(data));
	ft_set_width(i, data);
	data->total += i->st.st_blocks;
	return (0);
}

// int ft_get_data_entry(char *path, t_info *i, char *name, t_input_data *data)
// {
// 	i->path  = ft_strdup(path);
// 	i->name  = ft_strdup(name);
// 	i->inode = ft_ulltoa((unsigned long long)i->st.st_ino);
// 	i->mTime = i->st.st_mtime;
// 	i->aTime = i->st.st_atime;
// 	i->links = ft_itoa((int)i->st.st_nlink);
// 	i->perm  = ft_get_perm(i->st.st_mode);
// 	if (i->perm)
// 		i->type = i->perm[0];
// 	if (!data->has_dir && i->type == 'd')
// 		data->has_dir = TRUE;
// 	i->has_xattr = ft_has_xattr(path);
// 	i->owner = ft_get_owner(i->st.st_uid);
// 	i->group = ft_get_group(i->st.st_gid);
// 	i->link_target = ft_get_link(path);
// 	if (S_ISBLK(i->st.st_mode) || S_ISCHR(i->st.st_mode))
// 	{
// 		i->dev_major = ft_itoa((int)major(i->st.st_rdev));
// 		i->dev_minor = ft_itoa((int)minor(i->st.st_rdev));
// 		i->size = ft_strdup("");
// 	}
// 	else
// 		i->size = ft_itoa((int)i->st.st_size);
// 	if (has_null_field(i))
// 	{
// 		ft_putstr_fd(PROG_NAME ": memory exhausted\n", STDERR_FILENO);
// 		data->exit_code = 2;
// 		data->fatal = 1;
// 		return (1);
// 	}
// 	ft_set_width(i, data);
// 	data->total += i->st.st_blocks;
// 	return (0);
// }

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

//	recorre el directorio y guarda una lista con la informacion de cada
//	archivo/directorio encontrado
//	la lista se crea ya ordenadamente con respecto los flags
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
