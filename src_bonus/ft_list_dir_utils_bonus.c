/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_list_dir_utils_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yparthen <yparthen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 19:54:38 by yparthen          #+#    #+#             */
/*   Updated: 2026/10/19 19:54:38 by yparthen         ###   ########.fr       */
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
void	compose_dev_size(t_list **lst, t_input_data *data)
{
	t_list	*cur;
	t_info	*i;
	int		len;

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

/*
**  has_null_field — TRUE si alguna asignacion de ft_get_data_entry fallo.
**  link_target queda fuera: es NULL legitimamente si no es un symlink.
*/
int	has_null_field(t_info *f)
{
	return (!f->path || !f->name || !f->inode || !f->links
		|| !f->perm || !f->owner || !f->group || !f->size);
}

/*
**  fill_size — para dispositivos de bloque/caracter ls no muestra el
**  tamaño sino "major, minor"; el campo size se compone despues, en
**  compose_dev_size, cuando ya se conocen los anchos del directorio.
*/
void	fill_size(t_info *i, t_input_data *data)
{
	if (S_ISBLK(i->st.st_mode) || S_ISCHR(i->st.st_mode))
	{
		i->dev_major = ft_itoa((int)major(i->st.st_rdev));
		i->dev_minor = ft_itoa((int)minor(i->st.st_rdev));
		i->size = ft_strdup("");
	}
	else if (data->is_h)
		i->size = ft_size_human(i->st.st_size);
	else
		i->size = ft_itoa((int)i->st.st_size);
}

void	fill_meta(char *path, t_info *i)
{
	i->path = ft_strdup(path);
	if (i->st.st_ino == 0)
		i->inode = ft_strdup("?");
	else
		i->inode = ft_ulltoa((unsigned long long)i->st.st_ino);
	i->mtime = i->st.st_mtime;
	i->atime = i->st.st_atime;
	i->links = ft_itoa((int)i->st.st_nlink);
	i->perm = ft_get_perm(i->st.st_mode);
	i->has_xattr = ft_has_xattr(path);
	i->has_acl = ft_has_acl(path);
	i->has_selinux = ft_has_selinux(path);
	i->owner = ft_get_owner(i->st.st_uid);
	i->group = ft_get_group(i->st.st_gid);
	i->link_target = ft_get_link(path);
}
